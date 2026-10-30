#!/usr/bin/env python3
"""Build CUnit, Unity, Check, and theft runners for a dispatch directory."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
import tempfile
from pathlib import Path

FRAMEWORKS = ("cunit", "unity", "check", "theft")
BINARIES = {
    "cunit": "runner_cunit",
    "unity": "runner_unity",
    "check": "runner_check",
    "theft": "runner_theft",
}


def repo_root() -> Path:
    return Path(__file__).resolve().parents[1]


def scenario_dir(root: Path) -> Path:
    return root / "tool" / "scenario"


def unity_dir(root: Path) -> Path:
    return root / "tool" / "frameworks" / "unity"


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        prog="build-framework-runners.py",
        description=(
            "Compile runner_cunit, runner_unity, runner_check, and runner_theft "
            "for any directory that holds a dispatch suite."
        ),
    )
    parser.add_argument(
        "--program-dir",
        type=Path,
        help="One dispatch directory (scenario_dispatch.c, scenarios/, golden/, testset.txt).",
    )
    parser.add_argument("--programs-dir", type=Path, help="Directory with one subdirectory per program.")
    parser.add_argument("--program", help="Program name under --programs-dir.")
    parser.add_argument(
        "--programs-file",
        type=Path,
        help="Program names, one per line. '#' starts a comment.",
    )
    parser.add_argument(
        "--framework",
        action="append",
        choices=FRAMEWORKS,
        dest="frameworks",
        help="Framework to build. Repeat for more than one. Default: all four.",
    )
    args = parser.parse_args(argv)
    if args.program_dir is None and args.programs_dir is None:
        parser.error("pass --program-dir or --programs-dir")
    if args.program_dir is not None and (args.programs_dir or args.program or args.programs_file):
        parser.error("--program-dir is separate from --programs-dir")
    if args.programs_dir is not None and args.program is None and args.programs_file is None:
        parser.error("pass --program or --programs-file with --programs-dir")
    if not args.frameworks:
        args.frameworks = list(FRAMEWORKS)
    return args


def program_dirs(args: argparse.Namespace) -> list[Path]:
    if args.program_dir is not None:
        return [args.program_dir]
    if args.program:
        return [args.programs_dir / args.program]
    names: list[str] = []
    for raw in args.programs_file.read_text(encoding="utf-8").splitlines():
        line = raw.split("#", 1)[0].strip()
        if line:
            names.append(line)
    return [args.programs_dir / name for name in names]


def assume_missing(name: str) -> bool:
    raw = os.environ.get("FRAMEWORK_ASSUME_MISSING", "")
    return name in {part.strip() for part in raw.split(",") if part.strip()}


def pkg_env() -> dict[str, str]:
    env = os.environ.copy()
    extra = "/usr/local/lib/pkgconfig"
    current = env.get("PKG_CONFIG_PATH", "")
    env["PKG_CONFIG_PATH"] = extra if not current else extra + ":" + current
    return env


def pkg_flags(package: str) -> list[str] | None:
    proc = subprocess.run(
        ["pkg-config", "--cflags", "--libs", package],
        capture_output=True,
        text=True,
        env=pkg_env(),
    )
    if proc.returncode != 0:
        return None
    return proc.stdout.split()


def probe(name: str, root: Path) -> str | None:
    """Return an error string when the framework cannot be linked."""
    if assume_missing(name):
        return f"missing {name} headers or library"
    if name == "unity":
        if not (unity_dir(root) / "unity.h").is_file():
            return "missing unity headers or library"
        return None
    if name == "cunit":
        source = "#include <CUnit/CUnit.h>\nint main(void){return 0;}\n"
        flags = ["-lcunit"]
    elif name == "check":
        source = "#include <check.h>\nint main(void){return 0;}\n"
        flags = pkg_flags("check")
        if flags is None:
            return "missing check headers or library"
    elif name == "theft":
        source = "#include <theft.h>\nint main(void){return 0;}\n"
        flags = pkg_flags("libtheft")
        if flags is None:
            flags = ["-I/usr/local/include", "-L/usr/local/lib", "-ltheft", "-lm"]
    else:
        return f"unknown framework {name}"
    with tempfile.TemporaryDirectory(prefix="framework-probe-") as raw:
        path = Path(raw) / "probe.c"
        path.write_text(source, encoding="utf-8")
        binary = Path(raw) / "probe"
        proc = subprocess.run(
            ["gcc", "-Werror", str(path), "-o", str(binary), *flags],
            capture_output=True,
            text=True,
            env=pkg_env(),
        )
    if proc.returncode != 0:
        return f"missing {name} headers or library"
    return None


def compile_tokens(program: Path) -> tuple[list[str], list[str]]:
    script = program / "compile_cunit.txt"
    if script.is_file():
        tokens = script.read_text(encoding="utf-8").replace("\\\n", " ").split()
        flags: list[str] = []
        sources: list[str] = []
        index = 0
        while index < len(tokens):
            token = tokens[index]
            if token == "gcc":
                index += 1
                continue
            if token == "-o" and index + 1 < len(tokens):
                index += 2
                continue
            if token.endswith(".c"):
                name = Path(token).name
                if "ts_cunit" in token or name in {"scenario_runner.c", "scenario_exec.c"}:
                    index += 1
                    continue
                sources.append(token)
                index += 1
                continue
            flags.append(token)
            index += 1
        return flags, sources
    sources = []
    for path in sorted(program.glob("*.c")):
        if path.name == "scenario_dispatch.c" or path.name.startswith(("muta", "__")):
            continue
        sources.append(path.name)
    if (program / "scenario_dispatch.c").is_file():
        sources.append("scenario_dispatch.c")
    return ["-I.", f"-I{scenario_dir(repo_root())}", "-w"], sources


def link_line(program: Path, framework: str, root: Path) -> list[str]:
    flags, sources = compile_tokens(program)
    engine = root / "tool" / "frameworks" / f"runner_{framework}.c"
    objects = [
        str(scenario_dir(root) / "scenario_exec.c"),
        str(engine),
        *sources,
    ]
    if framework == "unity":
        objects.append(str(unity_dir(root) / "unity.c"))
        flags = [*flags, f"-I{unity_dir(root)}"]
    if f"-I{scenario_dir(root)}" not in flags and "-I../../tool/scenario" not in flags:
        flags.append(f"-I{scenario_dir(root)}")
    libs: list[str] = []
    if framework == "cunit":
        libs = ["-lcunit"]
    elif framework == "check":
        libs = pkg_flags("check") or ["-pthread", "-lcheck_pic", "-lrt", "-lm", "-lsubunit"]
    elif framework == "theft":
        libs = pkg_flags("libtheft") or ["-I/usr/local/include", "-L/usr/local/lib", "-ltheft", "-lm"]
    if "-lm" not in flags and "-lm" not in libs:
        libs.append("-lm")
    return [
        "gcc",
        *flags,
        "-w",
        *objects,
        *libs,
        "-o",
        BINARIES[framework],
    ]


def qualifies(program: Path) -> str | None:
    if not (program / "scenario_dispatch.c").is_file():
        return "missing scenario_dispatch.c"
    if not (program / "scenarios").is_dir():
        return "missing scenarios/"
    if not (program / "golden").is_dir():
        return "missing golden/"
    if not (program / "testset.txt").is_file():
        return "missing testset.txt"
    return None


def build_one(program: Path, frameworks: list[str], root: Path) -> int:
    reason = qualifies(program)
    if reason is not None:
        print(f"{program}: failed: {reason}", file=sys.stderr)
        return 1
    failed = 0
    for name in frameworks:
        missing = probe(name, root)
        if missing is not None:
            print(f"{name}: failed: {missing}", file=sys.stderr)
            failed = 1
            continue
        command = link_line(program, name, root)
        print("link:", " ".join(command))
        proc = subprocess.run(command, cwd=program, capture_output=True, text=True)
        if proc.returncode != 0 or not (program / BINARIES[name]).is_file():
            detail = (proc.stderr or proc.stdout).strip()
            print(f"{name}: failed: {detail}", file=sys.stderr)
            failed = 1
            continue
        print(f"{name}: wrote {BINARIES[name]}")
    return failed


def main(argv: list[str] | None = None) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    root = repo_root()
    status = 0
    for program in program_dirs(args):
        if build_one(program.resolve(), args.frameworks, root) != 0:
            status = 1
    return status


if __name__ == "__main__":
    sys.exit(main())
