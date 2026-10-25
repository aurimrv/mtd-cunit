#!/usr/bin/env python3
"""
Inspect a mutant for LLM kill-case generation.

Returns build-view context, Get on:, the detected function, and the calls
compiled into scenario_dispatch.c. Does not propose a scenario.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from scenario_cases import dispatch_calls, dispatch_signatures

# Allow `char *foo` (no space after *) as well as `char * foo` / `void foo`.
FUN_RE = re.compile(
    r"^(?:(?:static|extern)\s+)?"
    r"(?:BoundedQueue\s*\*|void|int|char\s*\*|double|float|long|short|"
    r"unsigned\s+int|size_t|struct\s+\w+\s*\*)\s*"
    r"([A-Za-z_][A-Za-z0-9_]*)\s*\(",
    re.MULTILINE,
)


def run(cmd: list[str], cwd: Path) -> str:
    cp = subprocess.run(cmd, cwd=str(cwd), capture_output=True)
    return (cp.stdout or b"").decode("utf-8", errors="replace") + (
        cp.stderr or b""
    ).decode("utf-8", errors="replace")


def build_view_text(program_dir: Path, session: str, mutant_id: int) -> str:
    run(["exemuta", "-build-view", "-x", str(mutant_id), session], cwd=program_dir)
    for name in (f"muta{mutant_id}_{session}", f"muta{mutant_id}_{session}.c"):
        p = program_dir / name
        if p.exists():
            try:
                return p.read_text(encoding="utf-8", errors="replace")
            except OSError:
                continue
    return ""


def detect_function(view: str, functions: list[str]) -> str | None:
    """
    Choose the function that *owns* the @…@ mutation site in build-view.

    Prefer the nearest enclosing definition before `@`. Never pick a callee
    merely because its name appears in the deleted fragment (e.g. `minn` inside
    `lcp`).
    """
    at = view.find("@")
    head = view if at < 0 else view[:at]
    found = FUN_RE.findall(head)
    for name in reversed(found):
        if name in functions:
            return name
    # First non-empty line often is the defining signature of the fragment.
    first = next((ln.strip() for ln in head.splitlines() if ln.strip()), "")
    for name in functions:
        if re.search(rf"\b{re.escape(name)}\s*\(", first):
            return name
    # Definition-shaped match before `@` only (not bare substring / callee).
    for name in functions:
        if re.search(
            rf"(?m)^[^\n]*\b{re.escape(name)}\s*\([^;]*\)\s*\{{",
            head,
        ):
            return name
    return functions[0] if functions else None


def inspect(program_dir: Path, session: str, mutant_id: int) -> dict:
    functions = [
        ln.split()[0]
        for ln in (program_dir / "functions.txt").read_text(encoding="utf-8").splitlines()
        if ln.strip()
    ]
    muta_out = run(
        ["muta", "-l", "-f", str(mutant_id), "-t", str(mutant_id), session],
        cwd=program_dir,
    )
    inspect_error = ""
    if "Error in mutant database" in muta_out or "Error Opening File" in muta_out:
        inspect_error = "proteum_mutant_database_error"
    view = ""
    if not inspect_error:
        view = build_view_text(program_dir, session, mutant_id)
    fn = detect_function(view, functions) or (functions[0] if functions else None)
    get_on = ""
    operator = ""
    for line in muta_out.splitlines():
        if "Get on:" in line:
            get_on = line.split("Get on:", 1)[1].strip()
        if "Operator:" in line and "(" in line:
            operator = line[line.find("(") + 1 : line.find(")")]

    view_ok = bool(view.strip()) and "@" in view
    inspect_usable = (not inspect_error) and view_ok

    return {
        "mutant_id": mutant_id,
        "operator": operator,
        "detected_function": fn,
        "get_on": get_on,
        "build_view": view.strip(),
        "functions": functions,
        "calls": dispatch_calls(program_dir),
        "signatures": dispatch_signatures(program_dir),
        "observe": ["return", "stdout", "stderr"],
        "inspect_error": inspect_error or None,
        "inspect_usable": inspect_usable,
        "instruction": (
            "Invent a scenario whose steps call only the listed signatures. "
            "A step may bind a returned pointer; a later step passes it as @name. "
            "scenario_new_<Type> allocates a struct the program does not construct. "
            "A parameter named fname, filename, path, or file is file contents. "
            "observe is a subset of return, stdout, stderr. "
            "The original runner writes golden/<id>.trace; a mutant dies when its "
            "trace differs. "
            "If still alive after LLM_GEN_MODELS is exhausted, write an elaborated equivalence "
            "rationality_summary explaining WHY the mutation may be equivalent "
            "(semantics / dead code / unreachable difference), referencing Get on: "
            "and build_view — do NOT only say it survived N attempts."
        ),
    }


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--program-dir", required=True)
    p.add_argument("--session", required=True)
    p.add_argument("--mutant-id", type=int, required=True)
    args = p.parse_args()
    print(
        json.dumps(
            inspect(Path(args.program_dir).resolve(), args.session, args.mutant_id),
            indent=2,
        )
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
