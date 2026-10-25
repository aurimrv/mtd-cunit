#!/usr/bin/env python3
"""Validate scenario JSON files against schema/scenario.schema.json.

Uses the jsonschema package when installed (full Draft 2020-12). Otherwise
applies the same constraints this schema declares, so a file can still be
checked after editing.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import Any

SCHEMA_PATH = (
    Path(__file__).resolve().parent.parent / "schema" / "scenario.schema.json"
)

ID_RE = re.compile(r"^[A-Za-z0-9][A-Za-z0-9_.-]*$")
IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")


def _id_matches_filename(ident: str, path: Path) -> bool:
    name = path.name
    return name in {f"{ident}.json", f"{ident}.scenario.json"}


def _load(path: Path) -> Any:
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except json.JSONDecodeError as exc:
        raise ValueError(f"{path}: invalid JSON ({exc})") from exc


def _check_arg(value: Any, where: str, errors: list[str]) -> None:
    if value is None or isinstance(value, (bool, int, float, str)):
        if isinstance(value, str) and len(value) > 8192:
            errors.append(f"{where}: string longer than 8192")
        return
    if isinstance(value, list):
        if len(value) > 4096:
            errors.append(f"{where}: array longer than 4096")
            return
        for i, item in enumerate(value):
            if isinstance(item, list) or isinstance(item, dict):
                errors.append(f"{where}[{i}]: nested arrays/objects are not allowed")
            else:
                _check_arg(item, f"{where}[{i}]", errors)
        return
    errors.append(f"{where}: unsupported value type {type(value).__name__}")


def validate_document(doc: Any, *, path: str = "<stdin>") -> list[str]:
    errors: list[str] = []
    if not isinstance(doc, dict):
        return [f"{path}: root must be an object"]
    allowed = {"$schema", "id", "steps", "observe"}
    extra = set(doc) - allowed
    if extra:
        errors.append(f"{path}: unknown properties: {sorted(extra)}")
    for key in ("id", "steps", "observe"):
        if key not in doc:
            errors.append(f"{path}: missing required property {key!r}")
    if errors and "id" not in doc:
        return errors

    ident = doc.get("id")
    if "id" in doc:
        if not isinstance(ident, str) or not ID_RE.fullmatch(ident) or len(ident) > 64:
            errors.append(f"{path}: id must match {ID_RE.pattern} and be 1..64 chars")
        elif path not in ("<stdin>", "") and not _id_matches_filename(ident, Path(path)):
            errors.append(
                f"{path}: id {ident!r} must match filename "
                f"{ident}.json or {ident}.scenario.json"
            )

    steps = doc.get("steps")
    if "steps" in doc:
        if not isinstance(steps, list) or not 1 <= len(steps) <= 64:
            errors.append(f"{path}: steps must be an array of 1..64 calls")
        else:
            for i, step in enumerate(steps):
                where = f"{path}: steps[{i}]"
                if not isinstance(step, dict):
                    errors.append(f"{where} must be an object")
                    continue
                extra_s = set(step) - {"call", "args", "bind"}
                if extra_s:
                    errors.append(f"{where}: unknown properties {sorted(extra_s)}")
                bind = step.get("bind")
                if "bind" in step and (
                    not isinstance(bind, str) or not IDENT_RE.fullmatch(bind) or len(bind) > 64
                ):
                    errors.append(f"{where}: bind must be an identifier")
                call = step.get("call")
                if not isinstance(call, str) or not IDENT_RE.fullmatch(call) or len(call) > 128:
                    errors.append(f"{where}: call must be an identifier")
                if "args" in step:
                    args = step["args"]
                    if not isinstance(args, dict) or len(args) > 32:
                        errors.append(f"{where}: args must be an object with ≤32 keys")
                    else:
                        for name, value in args.items():
                            if not isinstance(name, str) or not IDENT_RE.fullmatch(name):
                                errors.append(f"{where}: bad arg name {name!r}")
                            _check_arg(value, f"{where}.args.{name}", errors)

    observe = doc.get("observe")
    if "observe" in doc:
        if not isinstance(observe, list) or not 1 <= len(observe) <= 32:
            errors.append(f"{path}: observe must be an array of 1..32 channels")
        else:
            seen: set[str] = set()
            for channel in observe:
                if not isinstance(channel, str) or not IDENT_RE.fullmatch(channel) or len(channel) > 64:
                    errors.append(f"{path}: bad observe channel {channel!r}")
                    continue
                if channel in seen:
                    errors.append(f"{path}: duplicate observe channel {channel!r}")
                seen.add(channel)
    return errors


def validate_with_jsonschema(doc: Any, schema: dict) -> list[str] | None:
    try:
        import jsonschema
    except ImportError:
        return None
    validator = jsonschema.Draft202012Validator(schema)
    return [
        f"{'/'.join(str(p) for p in err.absolute_path) or '<root>'}: {err.message}"
        for err in validator.iter_errors(doc)
    ]


def validate_file(path: Path, schema: dict) -> list[str]:
    doc = _load(path)
    js_errors = validate_with_jsonschema(doc, schema)
    if js_errors is not None:
        # Still enforce id == filename (schema cannot see the path).
        extra = validate_document(doc, path=str(path))
        extra = [e for e in extra if "does not match file stem" in e]
        return js_errors + extra
    return validate_document(doc, path=str(path))


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("paths", nargs="+", help="Scenario JSON files")
    args = p.parse_args()
    schema = json.loads(SCHEMA_PATH.read_text(encoding="utf-8"))
    failed = 0
    for raw in args.paths:
        path = Path(raw)
        try:
            errors = validate_file(path, schema)
        except ValueError as exc:
            print(exc, file=sys.stderr)
            failed += 1
            continue
        if errors:
            failed += 1
            print(f"INVALID {path}", file=sys.stderr)
            for err in errors:
                print(f"  {err}", file=sys.stderr)
        else:
            print(f"OK {path}")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
