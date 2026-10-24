#!/usr/bin/env python3
"""Copy selected programs into an empty experiment directory.

Sources come from programs-c99-with-cunit. Each selected program receives its
own .c/.h sources, functions.txt, compile lines, and scenario_dispatch.c.
Scenarios and golden traces start empty. Run this once before creating a
Proteum session.

Selection matches clean-programs.sh: --program names one program and ignores
--programs-file. Otherwise every name in --programs-file is prepared.
"""

from __future__ import annotations

import argparse
import re
import shutil
import sys
from pathlib import Path

SIG_RE = re.compile(
    r"^(?P<ret>void|int|char\s*\*|double|float|long)\s+"
    r"(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*\((?P<params>[^;]*)\)\s*\{",
    re.M,
)
PARAM_RE = re.compile(
    r"(?P<type>int|double|float|long|char)\s*(?P<ptr>\*+)?\s*"
    r"(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*(?P<array>\[\s*\])?"
)
NAME_RE = re.compile(r"^[A-Za-z0-9._-]+$")
SKIP_NAMES = {"main"}
SOURCE_DIRNAME = "programs-c99-with-cunit"


def program_sources(src: Path) -> list[Path]:
    files: list[Path] = []
    for path in sorted(src.glob("*.c")) + sorted(src.glob("*.h")):
        if path.name.startswith("muta") or path.name.startswith("__"):
            continue
        files.append(path)
    return files


def parse_functions(text: str) -> list[tuple[str, str, list[tuple[str, str]]]]:
    found: list[tuple[str, str, list[tuple[str, str]]]] = []
    for match in SIG_RE.finditer(text):
        name = match.group("name")
        if name in SKIP_NAMES:
            continue
        ret = " ".join(match.group("ret").split())
        params_src = match.group("params").strip()
        if params_src in {"", "void"}:
            found.append((ret, name, []))
            continue
        params: list[tuple[str, str]] = []
        ok = True
        for raw in params_src.split(","):
            piece = raw.strip()
            pm = PARAM_RE.fullmatch(piece)
            if pm is None:
                ok = False
                break
            kind = "array" if pm.group("array") or pm.group("ptr") else "scalar"
            base = pm.group("type")
            if base == "char" and kind == "array":
                kind = "string"
            elif kind == "array" and base == "int":
                kind = "ints"
            elif kind == "scalar" and base in {"int", "long"}:
                kind = "int"
            elif kind == "scalar" and base in {"double", "float"}:
                kind = "double"
            else:
                ok = False
                break
            params.append((kind, pm.group("name")))
        if ok:
            found.append((ret, name, params))
    return found


def c_string(text: str) -> str:
    return '"' + text.replace("\\", "\\\\").replace('"', '\\"') + '"'


def emit_dispatch(functions: list[tuple[str, str, list[tuple[str, str]]]]) -> str:
    lines = [
        '#include "scenario_program.h"',
        "",
        "#include <stdio.h>",
        "#include <stdlib.h>",
        "#include <string.h>",
        "",
    ]
    for ret, name, params in functions:
        if params:
            rendered = []
            for kind, pname in params:
                if kind == "string":
                    rendered.append(f"char {pname}[]")
                elif kind == "ints":
                    rendered.append(f"int {pname}[]")
                elif kind == "double":
                    rendered.append(f"double {pname}")
                else:
                    rendered.append(f"int {pname}")
            signature = ", ".join(rendered)
        else:
            signature = "void"
        lines.append(f"extern {ret} {name}({signature});")
    lines.extend(
        [
            "",
            "int scenario_dispatch(const char *call,",
            "                      int argc,",
            "                      const char *const *names,",
            "                      const char *const *values,",
            "                      char *ret,",
            "                      size_t ret_sz)",
            "{",
        ]
    )
    for ret, name, params in functions:
        lines.append(f"    if (strcmp(call, {c_string(name)}) == 0) {{")
        call_args: list[str] = []
        for kind, pname in params:
            if kind == "string":
                lines.append(f"        char {pname}_buf[8192];")
                lines.append(
                    f"        snprintf({pname}_buf, sizeof {pname}_buf, \"%s\", "
                    f"scenario_find_arg(argc, names, values, {c_string(pname)}));"
                )
                call_args.append(f"{pname}_buf")
            elif kind == "ints":
                lines.append(f"        int {pname}_buf[4096];")
                lines.append(
                    f"        scenario_parse_ints(scenario_find_arg(argc, names, values, {c_string(pname)}), "
                    f"{pname}_buf, 4096);"
                )
                call_args.append(f"{pname}_buf")
            elif kind == "double":
                lines.append(
                    f"        double {pname}_val = atof(scenario_find_arg(argc, names, values, {c_string(pname)}));"
                )
                call_args.append(f"{pname}_val")
            else:
                lines.append(
                    f"        int {pname}_val = atoi(scenario_find_arg(argc, names, values, {c_string(pname)}));"
                )
                call_args.append(f"{pname}_val")
        invocation = f"{name}({', '.join(call_args)})"
        if ret == "void":
            lines.append(f"        {invocation};")
            lines.append("        if (ret_sz > 0) ret[0] = '\\0';")
        elif ret in {"double", "float"}:
            lines.append(f"        double result = {invocation};")
            lines.append('        snprintf(ret, ret_sz, "%.17g", result);')
        elif ret == "char *":
            lines.append(f"        char *result = {invocation};")
            lines.append('        snprintf(ret, ret_sz, "%s", result != NULL ? result : "");')
        else:
            lines.append(f"        long result = {invocation};")
            lines.append('        snprintf(ret, ret_sz, "%ld", result);')
        lines.append("        return 0;")
        lines.append("    }")
    lines.extend(
        [
            "    (void)argc;",
            "    (void)names;",
            "    (void)values;",
            "    (void)ret;",
            "    (void)ret_sz;",
            "    return 1;",
            "}",
            "",
        ]
    )
    return "\n".join(lines)


def write_compile(dest: Path, sources: list[str], instrumented_stem: str) -> None:
    objs = " ".join(sources + ["../../tool/scenario/scenario_runner.c", "scenario_dispatch.c"])
    (dest / "compile_cunit.txt").write_text(
        f"gcc -I. -I../../tool/scenario -w {objs} -lm -o runner\n",
        encoding="utf-8",
    )
    inst = f"__{instrumented_stem}_inst.c __{instrumented_stem}_pp.c"
    (dest / "compile_cunit_instrum.txt").write_text(
        "gcc -I. -I$PROTEUMIMHOME -I../../tool/scenario -w "
        f"{inst} ../../tool/scenario/scenario_runner.c scenario_dispatch.c -lm -o runner_instr\n",
        encoding="utf-8",
    )


def read_names(programs_file: Path | None, only_program: str | None) -> list[str]:
    if only_program:
        raw_lines = [only_program]
    else:
        assert programs_file is not None
        raw_lines = programs_file.read_text(encoding="utf-8").splitlines()
    names: list[str] = []
    for raw in raw_lines:
        name = raw.split("#", 1)[0]
        name = "".join(name.split())
        if not name:
            continue
        if NAME_RE.fullmatch(name) is None:
            raise SystemExit(f"error: invalid program name: {name}")
        names.append(name)
    if not names:
        raise SystemExit("error: no program names selected")
    return names


def has_session(dest: Path, name: str) -> bool:
    return (dest / f"S_{name}.IND").exists() or (dest / "mutants").is_dir()


def prepare_one(source_root: Path, programs_dir: Path, name: str) -> list[str]:
    src = source_root / name
    if not src.is_dir():
        raise SystemExit(f"error: source program not found: {src}")
    dest = programs_dir / name
    if dest.exists() and has_session(dest, name):
        raise SystemExit(
            f"error: {dest} already has a Proteum session; clean it before preparing again"
        )
    if dest.exists():
        shutil.rmtree(dest)
    dest.mkdir(parents=True)
    copied: list[str] = []
    blobs: list[str] = []
    for path in program_sources(src):
        shutil.copy2(path, dest / path.name)
        copied.append(path.name)
        if path.suffix == ".c":
            blobs.append(path.read_text(encoding="utf-8", errors="replace"))
    functions_txt = src / "functions.txt"
    if functions_txt.is_file():
        shutil.copy2(functions_txt, dest / "functions.txt")
    functions = parse_functions("\n".join(blobs))
    (dest / "scenario_dispatch.c").write_text(emit_dispatch(functions), encoding="utf-8")
    stem = next((Path(item).stem for item in copied if item.endswith(".c")), name)
    write_compile(dest, [item for item in copied if item.endswith(".c")], stem)
    (dest / "scenarios").mkdir()
    (dest / "golden").mkdir()
    (dest / "scenarios" / ".gitkeep").write_text("", encoding="utf-8")
    (dest / "golden" / ".gitkeep").write_text("", encoding="utf-8")
    (dest / "testset.txt").write_text("", encoding="utf-8")
    return [fn for _, fn, _ in functions]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--programs-dir", type=Path, required=True)
    parser.add_argument("--programs-file", type=Path, default=None)
    parser.add_argument("--program", default=None)
    args = parser.parse_args()
    if args.program is None and args.programs_file is None:
        parser.error("--programs-file or --program is required")
    if args.program is None and not args.programs_file.is_file():
        raise SystemExit(f"error: programs file not found: {args.programs_file}")

    repo = Path(__file__).resolve().parent.parent
    source_root = repo / SOURCE_DIRNAME
    if not source_root.is_dir():
        raise SystemExit(f"error: source directory not found: {source_root}")
    programs_dir = args.programs_dir
    if not programs_dir.is_absolute():
        programs_dir = Path.cwd() / programs_dir
    programs_dir.mkdir(parents=True, exist_ok=True)
    programs_dir = programs_dir.resolve()

    names = read_names(args.programs_file, args.program)
    for name in names:
        calls = prepare_one(source_root, programs_dir, name)
        shown = ", ".join(calls) if calls else "(no direct calls)"
        print(f"prepared {name}: {shown}")
    print(f"Done: {len(names)} program(s) in {programs_dir}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
