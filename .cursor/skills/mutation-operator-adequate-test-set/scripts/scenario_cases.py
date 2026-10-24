"""Install, capture, and discard scenario tests for one program directory.

A scenario is kept only by the caller. This module writes the JSON, the lowered
steps file, and the testset lines, and can remove all of them again.
"""

from __future__ import annotations

import json
import re
import subprocess
from pathlib import Path
from typing import Any

from lower_scenario import lower_file
from validate_scenario import validate_document

OBSERVE_CHANNELS = frozenset({"return", "stdout", "stderr"})
CALL_RE = re.compile(r'strcmp\(\s*call\s*,\s*"([A-Za-z_][A-Za-z0-9_]*)"\s*\)')
EXTERN_RE = re.compile(r"^extern\s+.+?;", re.M)
ID_SAFE_RE = re.compile(r"[^A-Za-z0-9_.-]+")


def run(cmd: list[str], cwd: Path) -> subprocess.CompletedProcess[str]:
    cp = subprocess.run(cmd, cwd=str(cwd), capture_output=True)

    def _dec(data: bytes | None) -> str:
        return (data or b"").decode("utf-8", errors="replace")

    return subprocess.CompletedProcess(
        args=cp.args,
        returncode=cp.returncode,
        stdout=_dec(cp.stdout),
        stderr=_dec(cp.stderr),
    )


def run_tty(cmd: list[str], cwd: Path) -> subprocess.CompletedProcess[str]:
    """Proteum tcase/exemuta call tcgetattr on stdin and need a TTY."""
    wrapped = ["script", "-q", "-e", "-c", subprocess.list2cmdline(cmd), "/dev/null"]
    return run(wrapped, cwd=cwd)


def scenario_id_for(operator: str, mutant_id: int, iteration: int) -> str:
    safe = ID_SAFE_RE.sub("-", operator).strip("-") or "op"
    ident = f"{safe}-m{mutant_id}-a{iteration}"
    if not ident[0].isalnum():
        ident = f"t{ident}"
    return ident[:64]


def dispatch_text(program_dir: Path) -> str:
    path = program_dir / "scenario_dispatch.c"
    if not path.exists():
        return ""
    return path.read_text(encoding="utf-8", errors="replace")


def dispatch_calls(program_dir: Path) -> list[str]:
    seen: list[str] = []
    for name in CALL_RE.findall(dispatch_text(program_dir)):
        if name not in seen:
            seen.append(name)
    return seen


def dispatch_signatures(program_dir: Path) -> list[str]:
    return [line.strip() for line in EXTERN_RE.findall(dispatch_text(program_dir))]


def testset_paths(program_dir: Path, operator: str) -> list[Path]:
    return [
        program_dir / "testset.txt",
        program_dir / f"testset_{operator}.txt",
    ]


def ensure_scenario_dirs(program_dir: Path, operator: str) -> None:
    (program_dir / "scenarios").mkdir(parents=True, exist_ok=True)
    (program_dir / "golden").mkdir(parents=True, exist_ok=True)
    for path in testset_paths(program_dir, operator):
        path.write_text("", encoding="utf-8")


def build_scenario(operator: str, mutant_id: int, iteration: int, body: dict[str, Any]) -> dict[str, Any]:
    if not isinstance(body, dict):
        raise ValueError("scenario must be an object")
    return {
        "id": scenario_id_for(operator, mutant_id, iteration),
        "steps": body.get("steps"),
        "observe": body.get("observe"),
    }


def scenario_errors(program_dir: Path, doc: dict[str, Any]) -> list[str]:
    filename = f"{doc.get('id', 'scenario')}.scenario.json"
    errors = validate_document(doc, path=filename)
    calls = set(dispatch_calls(program_dir))
    steps = doc.get("steps")
    if isinstance(steps, list):
        for index, step in enumerate(steps):
            if not isinstance(step, dict):
                continue
            call = step.get("call")
            if isinstance(call, str) and call not in calls:
                errors.append(f"steps[{index}]: call {call!r} is not in scenario_dispatch.c")
    observe = doc.get("observe")
    if isinstance(observe, list):
        for channel in observe:
            if isinstance(channel, str) and channel not in OBSERVE_CHANNELS:
                errors.append(
                    f"observe channel {channel!r} is not captured "
                    f"(allowed: {', '.join(sorted(OBSERVE_CHANNELS))})"
                )
    return errors


def install_scenario(program_dir: Path, doc: dict[str, Any]) -> Path:
    dest_dir = program_dir / "scenarios"
    dest_dir.mkdir(parents=True, exist_ok=True)
    (program_dir / "golden").mkdir(parents=True, exist_ok=True)
    dest = dest_dir / f"{doc['id']}.scenario.json"
    dest.write_text(json.dumps(doc, indent=2) + "\n", encoding="utf-8")
    lower_file(dest, program_dir)
    return dest


def _rewrite_lines(path: Path, lines: list[str]) -> None:
    text = "\n".join(lines)
    path.write_text(text + ("\n" if text else ""), encoding="utf-8")


def append_testset_id(path: Path, scenario_id: str) -> None:
    lines = path.read_text(encoding="utf-8").splitlines() if path.exists() else []
    if scenario_id not in lines:
        lines.append(scenario_id)
    _rewrite_lines(path, lines)


def remove_testset_id(path: Path, scenario_id: str) -> bool:
    if not path.exists():
        return False
    lines = path.read_text(encoding="utf-8").splitlines()
    kept = [line for line in lines if line.strip() != scenario_id]
    if len(kept) == len(lines):
        return False
    _rewrite_lines(path, kept)
    return True


def publish_scenario(program_dir: Path, operator: str, scenario_id: str) -> None:
    for path in testset_paths(program_dir, operator):
        append_testset_id(path, scenario_id)


def discard_scenario(program_dir: Path, operator: str, scenario_id: str) -> dict[str, Any]:
    removed_from: list[str] = []
    for path in testset_paths(program_dir, operator):
        if remove_testset_id(path, scenario_id):
            removed_from.append(path.name)
    removed_files: list[str] = []
    for relative in (
        f"scenarios/{scenario_id}.scenario.json",
        f"scenarios/{scenario_id}.steps",
        f"golden/{scenario_id}.trace",
    ):
        path = program_dir / relative
        if path.exists():
            path.unlink()
            removed_files.append(relative)
    return {"testset_removed": removed_from, "files_removed": removed_files}


def capture_original(program_dir: Path, scenario_id: str) -> subprocess.CompletedProcess[str]:
    return run(["./runner", "--scenario", scenario_id, "--capture"], cwd=program_dir)
