#!/usr/bin/env python3
"""Build programs-v2 from programs-c99-with-cunit sources and a scenario runner.

Copies each program's own C sources (not harnesses, sessions, or mutants) and
emits scenario_dispatch.c for function definitions the generator can call.
"""

from __future__ import annotations

import argparse
import re
import shutil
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

SKIP_NAMES = {"main"}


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
            lines.append('        if (ret_sz > 0) ret[0] = \'\\0\';')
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


def build_program(src: Path, dest_root: Path) -> dict:
    dest = dest_root / src.name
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
    if functions_txt.exists():
        shutil.copy2(functions_txt, dest / "functions.txt")
    functions = parse_functions("\n".join(blobs))
    (dest / "scenario_dispatch.c").write_text(emit_dispatch(functions), encoding="utf-8")
    stem = next((Path(name).stem for name in copied if name.endswith(".c")), src.name)
    write_compile(dest, [name for name in copied if name.endswith(".c")], stem)
    (dest / "scenarios").mkdir()
    (dest / "golden").mkdir()
    (dest / "testset.txt").write_text("", encoding="utf-8")
    return {"program": src.name, "sources": copied, "calls": [name for _, name, _ in functions]}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--dest", type=Path, required=True)
    args = parser.parse_args()
    source = args.source.resolve()
    dest = args.dest.resolve()
    dest.mkdir(parents=True, exist_ok=True)
    reports = []
    for program in sorted(p for p in source.iterdir() if p.is_dir()):
        reports.append(build_program(program, dest))
    for row in reports:
        print(f"{row['program']}: {', '.join(row['calls']) or '(no direct calls)'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
