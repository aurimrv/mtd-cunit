#!/usr/bin/env python3
"""Lower a validated scenario JSON file to scenarios/<id>.steps."""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from validate_scenario import SCHEMA_PATH, validate_file


def escape_value(text: str) -> str:
    return (
        text.replace("\\", "\\\\")
        .replace("\n", "\\n")
        .replace("\t", "\\t")
    )


def render_steps(doc: dict) -> str:
    lines: list[str] = []
    for channel in doc["observe"]:
        lines.append(f"observe {channel}")
    for step in doc["steps"]:
        lines.append(f"call {step['call']}")
        if step.get("bind"):
            lines.append(f"bind {step['bind']}")
        for name, value in (step.get("args") or {}).items():
            if isinstance(value, bool):
                text = "1" if value else "0"
            elif value is None:
                text = ""
            elif isinstance(value, list):
                text = ",".join("" if item is None else str(int(item) if isinstance(item, bool) else item) for item in value)
            else:
                text = str(value)
            lines.append(f"arg {name} {escape_value(text)}")
    lines.append("")
    return "\n".join(lines)


def lower_file(src: Path, root: Path) -> Path:
    schema = json.loads(SCHEMA_PATH.read_text(encoding="utf-8"))
    errors = validate_file(src, schema)
    if errors:
        raise SystemExit("INVALID\n" + "\n".join(errors))
    doc = json.loads(src.read_text(encoding="utf-8"))
    dest_dir = root / "scenarios"
    dest_dir.mkdir(parents=True, exist_ok=True)
    dest = dest_dir / f"{doc['id']}.steps"
    dest.write_text(render_steps(doc), encoding="utf-8")
    return dest


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scenario", type=Path, help="Scenario JSON file")
    parser.add_argument(
        "--root",
        type=Path,
        required=True,
        help="Program directory that contains scenarios/",
    )
    args = parser.parse_args()
    dest = lower_file(args.scenario.resolve(), args.root.resolve())
    print(dest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
