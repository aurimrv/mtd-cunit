#!/usr/bin/env python3
"""Remove a scenario that did not kill its target mutant.

Deletes the testset lines and scenario files, then ``tcase -d -x``,
``exemuta -exec``, and ``muta -l`` so Proteum kill marks match the suite.
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path
from typing import Any

sys.path.insert(0, str(Path(__file__).resolve().parent))
from _common import log_line, parse_muta_listing
from scenario_cases import discard_scenario, run, run_tty


def rollback(
    *,
    program_dir: Path,
    operator: str,
    session: str,
    mutant_id: int,
    scenario_id: str | None,
    proteum_tcase_index: int | None,
) -> dict[str, Any]:
    log_line(
        f"rollback begin mutant={mutant_id} scenario={scenario_id or '-'}",
        stream=sys.stderr,
    )
    discarded = (
        discard_scenario(program_dir, operator, scenario_id)
        if scenario_id
        else {"testset_removed": [], "files_removed": []}
    )
    tcase_deleted = False
    if proteum_tcase_index is not None and proteum_tcase_index > 0:
        log_line(f"tcase-delete begin index={proteum_tcase_index}", stream=sys.stderr)
        deleted = run_tty(
            ["tcase", "-d", "-x", str(proteum_tcase_index), session],
            cwd=program_dir,
        )
        tcase_deleted = deleted.returncode == 0
        log_line(
            f"tcase-delete end index={proteum_tcase_index} exit={deleted.returncode}",
            stream=sys.stderr,
        )

    mid = str(mutant_id)
    log_line(f"rollback exemuta begin mutant={mid}", stream=sys.stderr)
    executed = run_tty(
        ["exemuta", "-exec", "-trace", "-f", mid, "-t", mid, session],
        cwd=program_dir,
    )
    log_line(
        f"rollback exemuta end mutant={mid} exit={executed.returncode}",
        stream=sys.stderr,
    )
    listed = run(["muta", "-l", "-f", mid, "-t", mid, session], cwd=program_dir)
    life = parse_muta_listing(listed.stdout or "")
    return {
        "scenario_id": scenario_id,
        "testset_removed": discarded["testset_removed"],
        "files_removed": discarded["files_removed"],
        "tcase_deleted": tcase_deleted,
        "proteum_tcase_index": proteum_tcase_index,
        "exemuta_exec_ok": executed.returncode == 0,
        "mutant_id": mutant_id,
        "life_after_rollback": life.get("life"),
        "is_dead_after_rollback": bool(life.get("is_dead")),
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--program-dir", required=True)
    parser.add_argument("--operator", required=True)
    parser.add_argument("--session", required=True)
    parser.add_argument("--mutant-id", type=int, required=True)
    parser.add_argument("--scenario-id", default=None)
    parser.add_argument("--proteum-tcase-index", type=int, default=None)
    args = parser.parse_args()
    info = rollback(
        program_dir=Path(args.program_dir).resolve(),
        operator=args.operator,
        session=args.session,
        mutant_id=args.mutant_id,
        scenario_id=args.scenario_id,
        proteum_tcase_index=args.proteum_tcase_index,
    )
    print(json.dumps(info, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
