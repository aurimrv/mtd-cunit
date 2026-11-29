#!/usr/bin/env python3
"""Copy selected programs into an empty experiment directory.

Sources come from programs-c99-clean. Each selected program receives its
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

HEAD_RE = re.compile(
    r"^(?:const\s+)?(?:(?P<su>struct|union|enum)\s+)?"
    r"(?P<ret>[A-Za-z_][A-Za-z0-9_]*)\s*(?P<stars>\**)\s*"
    r"(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*\(",
    re.M,
)
PARAM_RE = re.compile(
    r"(?:const\s+)?(?:(?P<su>struct|union|enum)\s+)?"
    r"(?P<type>[A-Za-z_][A-Za-z0-9_]*)(?:\s+const)?\s*(?P<ptr>\**)\s*"
    r"(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*(?P<array>(?:\[\s*\])*)"
)
# A returned int * or long * is a small static array (jdate writes four ints).
# The return text is those values, not the pointer address.
POINTER_RETURN_SLOTS = 4
FILE_PARAM_NAMES = frozenset({"fname", "filename", "path", "file"})
NAME_RE = re.compile(r"^[A-Za-z0-9._-]+$")
SKIP_NAMES = {"main"}
SOURCE_DIRNAME = "programs-c99-clean"


def program_sources(src: Path) -> list[Path]:
    files: list[Path] = []
    for path in sorted(src.glob("*.c")) + sorted(src.glob("*.h")):
        if path.name.startswith("muta") or path.name.startswith("__"):
            continue
        if path.name == "scenario_dispatch.c":
            continue
        files.append(path)
    return files


class Param:
    def __init__(self, kind: str, name: str, decl: str) -> None:
        self.kind = kind
        self.name = name
        self.decl = decl


class Func:
    def __init__(
        self,
        name: str,
        ret_kind: str,
        ret_decl: str,
        params: list[Param],
        variadic: bool = False,
    ) -> None:
        self.name = name
        self.ret_kind = ret_kind
        self.ret_decl = ret_decl
        self.params = params
        self.variadic = variadic


def _read_balanced(text: str, start: int, open_ch: str, close_ch: str) -> tuple[str, int] | None:
    if start >= len(text) or text[start] != open_ch:
        return None
    depth = 0
    i = start
    while i < len(text):
        ch = text[i]
        if ch == open_ch:
            depth += 1
        elif ch == close_ch:
            depth -= 1
            if depth == 0:
                return text[start + 1 : i], i + 1
        i += 1
    return None


def _split_params(params_src: str) -> list[str] | None:
    parts: list[str] = []
    buf: list[str] = []
    depth = 0
    for ch in params_src:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append("".join(buf).strip())
            buf = []
            continue
        buf.append(ch)
    tail = "".join(buf).strip()
    if tail:
        parts.append(tail)
    return parts


def parse_typedefs(text: str) -> dict[str, str]:
    """Map a typedef name to its underlying spelling (`char *`, `FILE *`, `struct`, `int`)."""
    aliases: dict[str, str] = {}
    i = 0
    while True:
        j = text.find("typedef", i)
        if j < 0:
            break
        if j > 0 and (text[j - 1].isalnum() or text[j - 1] == "_"):
            i = j + 7
            continue
        k = j + len("typedef")
        while k < len(text) and text[k].isspace():
            k += 1
        if text.startswith(("struct", "union", "enum"), k):
            brace = text.find("{", k)
            semi = text.find(";", k)
            if brace != -1 and (semi == -1 or brace < semi):
                block = _read_balanced(text, brace, "{", "}")
                if block is None:
                    break
                after = text[block[1] : text.find(";", block[1])]
                # `} Ele, *Ele_Ptr` declares two names. Each star belongs to its name.
                for piece in after.split(","):
                    raw_name = "".join(piece.split())
                    stars = raw_name.count("*")
                    name = raw_name.replace("*", "")
                    if name and (name[0].isalpha() or name[0] == "_"):
                        aliases[name] = "struct" if stars == 0 else "struct" + " *" * stars
                i = text.find(";", block[1]) + 1
                continue
        semi = text.find(";", k)
        if semi < 0:
            break
        decl = " ".join(text[k:semi].split())
        match = re.fullmatch(
            r"(?P<base>.*?)\s*(?P<name>[A-Za-z_][A-Za-z0-9_]*)",
            decl,
        )
        if match is not None:
            aliases[match.group("name")] = match.group("base").strip()
        i = semi + 1
    return aliases


def _resolve(spelling: str, aliases: dict[str, str]) -> str:
    seen: set[str] = set()
    current = spelling.strip()
    while True:
        base = current.replace("*", "").strip()
        if base not in aliases or base in seen:
            stars = current.count("*")
            return f"{base}{' *' * stars}".strip() if stars else base
        seen.add(base)
        extra = current.count("*")
        current = f"{aliases[base]}{' *' * extra}".strip()


def _classify(spelling: str, name: str, aliases: dict[str, str]) -> tuple[str, str] | None:
    resolved = _resolve(spelling, aliases)
    base = resolved.replace("*", "").strip()
    depth = resolved.count("*")
    if base == "struct" or base.startswith(("struct ", "union ", "enum ")):
        if depth == 1:
            return "handle", spelling
        if depth == 2:
            return "handle_out", spelling
        return None
    if base == "FILE":
        if depth < 1:
            return None
        return "handle", spelling
    if base in {"int", "long", "short"} and depth == 0:
        return "int", "long" if base == "long" else "int"
    if base == "long" and depth >= 1:
        return "longs", "long *"
    if base in {"int", "short"} and depth >= 1:
        return "ints", "int *"
    if base in {"double", "float"} and depth == 0:
        return "double", base
    if base == "char" and depth == 0:
        return "char", "char"
    if base in {"double"} and depth >= 1:
        return "doubles", "double *"
    if base in {"float"} and depth >= 1:
        return "floats", "float *"
    if base == "char" and depth >= 1:
        if name.lower() in FILE_PARAM_NAMES:
            return "file", "char *"
        return "string", "char *"
    if base == "void" and depth == 0:
        return "void", "void"
    return None


def parse_functions(text: str) -> tuple[list[Func], list[str]]:
    aliases = parse_typedefs(text)
    found: list[Func] = []
    seen: set[str] = set()
    alloc: set[str] = set()
    for match in HEAD_RE.finditer(text):
        name = match.group("name")
        if name in SKIP_NAMES or name in seen:
            continue
        params_read = _read_balanced(text, match.end() - 1, "(", ")")
        if params_read is None:
            continue
        params_src, after = params_read
        if not text[after:].lstrip().startswith("{"):
            continue
        ret_spelling = match.group("ret")
        if match.group("su"):
            ret_spelling = f"{match.group('su')} {ret_spelling}"
        stars = match.group("stars")
        if stars:
            ret_spelling = f"{ret_spelling} {'*' * len(stars)}".strip()
        ret = _classify(ret_spelling, name, aliases)
        if ret is None:
            continue
        ret_kind, _ret_norm = ret
        params: list[Param] = []
        ok = True
        variadic = False
        raw_params = [] if params_src.strip() in {"", "void"} else _split_params(params_src)
        if raw_params is None:
            continue
        for piece in raw_params:
            if piece.strip() == "...":
                variadic = True
                continue
            pm = PARAM_RE.fullmatch(piece.strip())
            if pm is None:
                ok = False
                break
            ptr = pm.group("ptr") or ""
            brackets = pm.group("array") or ""
            extra = len(ptr) + brackets.count("[")
            spelling = pm.group("type")
            if pm.group("su"):
                spelling = f"{pm.group('su')} {spelling}"
            if extra:
                spelling = f"{spelling} {'*' * extra}".strip()
            classified = _classify(spelling, pm.group("name"), aliases)
            if classified is None:
                ok = False
                break
            kind, _norm = classified
            if kind == "void":
                ok = False
                break
            decl = spelling if kind != "int" else ("long" if pm.group("type") == "long" else "int")
            if kind == "ints":
                decl = f"{pm.group('type')} *"
            elif kind == "doubles":
                decl = "double *"
            elif kind == "floats":
                decl = "float *"
            elif kind == "string" or kind == "file":
                decl = "char *"
            elif kind == "char":
                decl = "char"
            elif kind == "double":
                decl = pm.group("type")
            elif kind == "handle":
                decl = spelling
                if aliases.get(pm.group("type")) == "struct":
                    alloc.add(pm.group("type"))
            elif kind == "handle_out":
                decl = spelling
            params.append(Param(kind, pm.group("name"), decl))
        if not ok:
            continue
        if ret_kind == "handle":
            ret_decl = ret_spelling
        elif ret_kind == "string":
            ret_decl = "char *"
        elif ret_kind == "char":
            ret_decl = "char"
        elif ret_kind == "double":
            ret_decl = match.group("ret") if match.group("ret") in {"double", "float"} else "double"
        elif ret_kind == "void":
            ret_decl = "void"
        elif ret_kind == "ints":
            ret_decl = "int *"
        elif ret_kind == "longs":
            ret_decl = "long *"
        elif ret_kind == "doubles":
            ret_decl = "double *"
        elif ret_kind == "floats":
            ret_decl = "float *"
        else:
            ret_decl = "long" if match.group("ret") == "long" else "int"
        seen.add(name)
        found.append(Func(name, ret_kind, ret_decl, params, variadic))
    return found, sorted(alloc)


def c_string(text: str) -> str:
    return '"' + text.replace("\\", "\\\\").replace('"', '\\"') + '"'


def _arg(name: str) -> str:
    return f"scenario_find_arg(argc, names, values, {c_string(name)})"


def _emit_variadic_call(fn: Func, lines: list[str], call_args: list[str]) -> None:
    """Call a function that ends in `...`. An empty format passes NULL.

    A format that contains `%` is printed with `%s`, so vprintf does not
    read arguments the scenario did not supply. `byebye` is this shape.
    """
    fmt_name = None
    fixed: list[str] = []
    for arg in call_args:
        if arg.startswith("__variadic_"):
            fmt_name = arg[len("__variadic_") :]
        else:
            fixed.append(arg)
    if fmt_name is None:
        lines.append(f"        {fn.name}({', '.join(fixed)});")
    else:
        prefix = ", ".join(fixed)
        comma = ", " if prefix else ""
        lines.append(f"        if ({fmt_name}_raw[0] == '\\0') {{")
        lines.append(f"            {fn.name}({prefix}{comma}NULL);")
        lines.append("        } else {")
        lines.append(
            f'            snprintf({fmt_name}_buf, sizeof {fmt_name}_buf, "%s", {fmt_name}_raw);'
        )
        lines.append(f"            if (strchr({fmt_name}_buf, '%') != NULL)")
        lines.append(f'                {fn.name}({prefix}{comma}"%s", {fmt_name}_buf);')
        lines.append("            else")
        lines.append(f"                {fn.name}({prefix}{comma}{fmt_name}_buf);")
        lines.append("        }")
    if fn.ret_kind == "void":
        lines.append("        if (ret_sz > 0) ret[0] = '\\0';")


def _emit_call(fn: Func, lines: list[str], opaque_handles: bool) -> None:
    lines.append(f"    if (strcmp(call, {c_string(fn.name)}) == 0) {{")
    call_args: list[str] = []
    array_dump: tuple[str, str, str] | None = None
    array_params = [
        param for param in fn.params if param.kind in {"ints", "longs", "doubles", "floats"}
    ]
    for param in fn.params:
        raw = _arg(param.name)
        if param.kind == "string":
            lines.append(f"        char {param.name}_buf[8192];")
            if fn.variadic:
                lines.append(f"        const char *{param.name}_raw = {raw};")
                call_args.append(f"__variadic_{param.name}")
            else:
                lines.append(
                    f'        snprintf({param.name}_buf, sizeof {param.name}_buf, "%s", {raw});'
                )
                call_args.append(f"{param.name}_buf")
        elif param.kind == "file":
            lines.append(f"        const char *{param.name}_path = scenario_temp_file({raw});")
            call_args.append(f"(char *){param.name}_path")
        elif param.kind == "ints":
            lines.append(f"        int {param.name}_buf[4096];")
            lines.append(f"        int {param.name}_n = scenario_parse_ints({raw}, {param.name}_buf, 4096);")
            call_args.append(f"{param.name}_buf")
            if len(array_params) == 1:
                array_dump = (param.name, "int", "%d")
        elif param.kind == "longs":
            lines.append(f"        int {param.name}_src[4096];")
            lines.append(f"        long {param.name}_buf[4096];")
            lines.append(f"        int {param.name}_n = scenario_parse_ints({raw}, {param.name}_src, 4096);")
            lines.append(f"        int {param.name}_i;")
            lines.append(
                f"        for ({param.name}_i = 0; {param.name}_i < {param.name}_n; {param.name}_i++)"
            )
            lines.append(f"            {param.name}_buf[{param.name}_i] = {param.name}_src[{param.name}_i];")
            call_args.append(f"{param.name}_buf")
            if len(array_params) == 1:
                array_dump = (param.name, "long", "%ld")
        elif param.kind == "doubles":
            lines.append(f"        double {param.name}_buf[4096];")
            lines.append(
                f"        int {param.name}_n = scenario_parse_doubles({raw}, {param.name}_buf, 4096);"
            )
            call_args.append(f"{param.name}_buf")
            if len(array_params) == 1:
                array_dump = (param.name, "double", "%.17g")
        elif param.kind == "floats":
            lines.append(f"        float {param.name}_buf[4096];")
            lines.append(
                f"        int {param.name}_n = scenario_parse_floats({raw}, {param.name}_buf, 4096);"
            )
            call_args.append(f"{param.name}_buf")
            if len(array_params) == 1:
                array_dump = (param.name, "float", "%.9g")
        elif param.kind == "double":
            lines.append(f"        {param.decl} {param.name}_val = atof({raw});")
            call_args.append(f"{param.name}_val")
        elif param.kind == "char":
            lines.append(f"        const char *{param.name}_raw = {raw};")
            lines.append(
                f"        char {param.name}_val = ({param.name}_raw[0] >= '0' && {param.name}_raw[0] <= '9')"
            )
            lines.append(f"            || {param.name}_raw[0] == '-' ? (char)atoi({param.name}_raw) : {param.name}_raw[0];")
            call_args.append(f"{param.name}_val")
        elif param.kind == "handle":
            handle_decl = "void *" if opaque_handles else param.decl
            lines.append(f"        {handle_decl} {param.name}_ptr = scenario_handle_get({raw});")
            lines.append(f"        if ({param.name}_ptr == NULL) return 1;")
            call_args.append(f"{param.name}_ptr")
        elif param.kind == "handle_out":
            slot_type = param.decl.strip()
            if slot_type.endswith("*"):
                slot_type = slot_type[:-1].strip()
            lines.append(f"        {slot_type} {param.name}_slot = NULL;")
            call_args.append(f"&{param.name}_slot")
        else:
            lines.append(f"        {param.decl} {param.name}_val = atoi({raw});")
            call_args.append(f"{param.name}_val")
    invocation = f"{fn.name}({', '.join(call_args)})"
    if fn.variadic:
        _emit_variadic_call(fn, lines, call_args)
        lines.append("        return 0;")
        lines.append("    }")
        return
    if fn.ret_kind == "void":
        lines.append(f"        {invocation};")
        if array_dump is not None:
            pname, _ctype, fmt = array_dump
            lines.append("        if (ret_sz > 0) {")
            lines.append("            size_t used = 0;")
            lines.append("            int i;")
            lines.append("            ret[0] = '\\0';")
            lines.append(f"            for (i = 0; i < {pname}_n && used + 1 < ret_sz; i++) {{")
            lines.append(
                f'                int wrote = snprintf(ret + used, ret_sz - used, "%s{fmt}", '
                f'i ? "," : "", {pname}_buf[i]);'
            )
            lines.append("                if (wrote < 0) break;")
            lines.append("                used += (size_t)wrote;")
            lines.append("            }")
            lines.append("        }")
        else:
            lines.append("        if (ret_sz > 0) ret[0] = '\\0';")
    elif fn.ret_kind == "double":
        lines.append(f"        {fn.ret_decl} result = {invocation};")
        lines.append('        snprintf(ret, ret_sz, "%.17g", result);')
    elif fn.ret_kind == "string":
        lines.append(f"        {fn.ret_decl} result = {invocation};")
        lines.append('        snprintf(ret, ret_sz, "%s", result != NULL ? result : "");')
    elif fn.ret_kind == "char":
        lines.append(f"        {fn.ret_decl} result = {invocation};")
        lines.append("        if (result >= 32 && result < 127)")
        lines.append('            snprintf(ret, ret_sz, "%c", result);')
        lines.append("        else")
        lines.append('            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);')
    elif fn.ret_kind in {"ints", "longs", "doubles", "floats"}:
        fmt = {"ints": "%d", "longs": "%ld", "doubles": "%.17g", "floats": "%.9g"}[fn.ret_kind]
        lines.append(f"        {fn.ret_decl} result = {invocation};")
        lines.append("        if (result == NULL) {")
        lines.append('            snprintf(ret, ret_sz, "null");')
        lines.append("        } else if (ret_sz > 0) {")
        lines.append("            size_t used = 0;")
        lines.append("            int i;")
        lines.append("            ret[0] = '\\0';")
        lines.append(
            f"            for (i = 0; i < {POINTER_RETURN_SLOTS} && used + 1 < ret_sz; i++) {{"
        )
        lines.append(
            f'                int wrote = snprintf(ret + used, ret_sz - used, "%s{fmt}", '
            "i ? \",\" : \"\", result[i]);"
        )
        lines.append("                if (wrote < 0) break;")
        lines.append("                used += (size_t)wrote;")
        lines.append("            }")
        lines.append("        }")
    elif fn.ret_kind == "handle":
        handle_ret = "void *" if opaque_handles else fn.ret_decl
        lines.append(f"        {handle_ret} result = {invocation};")
        lines.append(f"        if (result != NULL) {{")
        lines.append(f"            scenario_handle_put({_arg('__bind')}, result);")
        lines.append(f"            snprintf(ret, ret_sz, \"%s\", {_arg('__bind')});")
        lines.append("        } else {")
        lines.append('            snprintf(ret, ret_sz, "null");')
        lines.append("        }")
    else:
        lines.append(f"        {fn.ret_decl} result = {invocation};")
        lines.append('        snprintf(ret, ret_sz, "%ld", (long)result);')
    for param in fn.params:
        if param.kind == "handle_out":
            lines.append(f"        if ({param.name}_slot != NULL)")
            lines.append(f"            scenario_handle_put({_arg('__bind')}, {param.name}_slot);")
    lines.append("        return 0;")
    lines.append("    }")


def emit_dispatch(functions: list[Func], headers: list[str], alloc_types: list[str]) -> str:
    lines = [
        "#include <stdio.h>",
        "#include <stdlib.h>",
        "#include <string.h>",
        "#include <unistd.h>",
        "",
        '#include "scenario_program.h"',
        "",
    ]
    # A header is included only to size a struct this file allocates. Other
    # program types cross the call as void *, so a header that is not
    # standalone (print_tokens) is not required to compile the dispatcher.
    if alloc_types:
        for header in headers:
            lines.append(f'#include "{header}"')
        lines.append("")
    opaque_handles = not alloc_types
    for fn in functions:
        rendered = []
        for param in fn.params:
            if param.kind == "string" or param.kind == "file":
                rendered.append(f"char {param.name}[]")
            elif param.kind == "ints":
                rendered.append(f"int {param.name}[]")
            elif param.kind == "longs":
                rendered.append(f"long {param.name}[]")
            elif param.kind == "doubles":
                rendered.append(f"double {param.name}[]")
            elif param.kind == "floats":
                rendered.append(f"float {param.name}[]")
            elif param.kind == "double":
                rendered.append(f"{param.decl} {param.name}")
            elif param.kind == "char":
                rendered.append(f"char {param.name}")
            elif param.kind == "handle":
                rendered.append(
                    f"void *{param.name}" if opaque_handles else f"{param.decl} {param.name}"
                )
            elif param.kind == "handle_out":
                rendered.append(f"{param.decl} {param.name}")
            else:
                rendered.append(f"{param.decl} {param.name}")
        signature = ", ".join(rendered) if rendered else "void"
        if fn.variadic:
            signature = f"{signature}, ..." if rendered else "..."
        ret_decl = "void *" if opaque_handles and fn.ret_kind == "handle" else fn.ret_decl
        lines.append(f"extern {ret_decl} {fn.name}({signature});")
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
    for type_name in alloc_types:
        lines.append(f"    if (strcmp(call, {c_string('scenario_new_' + type_name)}) == 0) {{")
        lines.append(f"        {type_name} *result = calloc(1, sizeof({type_name}));")
        lines.append(f"        if (result != NULL) {{")
        lines.append(f"            scenario_handle_put({_arg('__bind')}, result);")
        lines.append(f'            snprintf(ret, ret_sz, "%s", {_arg("__bind")});')
        lines.append("        } else {")
        lines.append('            snprintf(ret, ret_sz, "null");')
        lines.append("        }")
        lines.append("        return 0;")
        lines.append("    }")
    for fn in functions:
        _emit_call(fn, lines, opaque_handles)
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
    headers: list[str] = []
    for path in program_sources(src):
        shutil.copy2(path, dest / path.name)
        copied.append(path.name)
        blobs.append(path.read_text(encoding="utf-8", errors="replace"))
        if path.suffix == ".h":
            headers.append(path.name)
    functions_txt = src / "functions.txt"
    if functions_txt.is_file():
        shutil.copy2(functions_txt, dest / "functions.txt")
    functions, alloc_types = parse_functions("\n".join(blobs))
    (dest / "scenario_dispatch.c").write_text(
        emit_dispatch(functions, headers, alloc_types),
        encoding="utf-8",
    )
    stem = next((Path(item).stem for item in copied if item.endswith(".c")), name)
    write_compile(dest, [item for item in copied if item.endswith(".c")], stem)
    (dest / "scenarios").mkdir()
    (dest / "golden").mkdir()
    (dest / "scenarios" / ".gitkeep").write_text("", encoding="utf-8")
    (dest / "golden" / ".gitkeep").write_text("", encoding="utf-8")
    (dest / "testset.txt").write_text("", encoding="utf-8")
    return [fn.name for fn in functions]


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
