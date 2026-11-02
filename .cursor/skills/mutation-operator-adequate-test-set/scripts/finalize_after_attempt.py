#!/usr/bin/env python3
"""
Finalize target (and collaterals) after a recorded attempt; sync alive list.

Reads the latest attempt outcome from the status JSON for --mutant-id.
If target_killed: status KILLED for target + collaterals.
If --mark-equivalent: status EQUIVALENT for target (no kill), then:
  muta -equiv -x <id> <session>
  append id to mutants/<OP>_equivalents.txt
"""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from _common import find_mutant, load_status, status_path
from mark_equivalent import mark_equivalent


# "mutat" matches mutation/mutated. It does not match "mutant".
_BUDGET_PHRASES = ("alive after", "still alive", "survived")
_SEMANTIC_PHRASES = (
    "get on",
    "mutat",
    "behaviour",
    "behavior",
    "observable",
    "stdout",
    "stderr",
    "return",
    "replac",
    "equivalent because",
    "identity",
    "unreachable",
    "dead code",
)


def summary_too_weak(summary: str) -> bool:
    """True when an equivalence note is only an attempt-budget claim.

    A note that also describes the change or the observable behaviour is kept,
    even if it mentions that the mutant survived some attempts.
    """
    text = summary.lower()
    if len(text) < 80:
        return True
    mentions_budget = any(phrase in text for phrase in _BUDGET_PHRASES)
    if not mentions_budget:
        return False
    return not any(phrase in text for phrase in _SEMANTIC_PHRASES)


def collateral_rationality(scenario_id: str | None, target_id: int) -> str:
    if scenario_id:
        return (
            f"Killed by scenario {scenario_id} generated for mutant {target_id}."
        )
    return f"Killed by the test case generated for mutant {target_id}."


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--program-dir", required=True)
    p.add_argument("--operator", required=True)
    p.add_argument("--mutant-id", type=int, required=True)
    p.add_argument("--mark-equivalent", action="store_true")
    p.add_argument("--rationality-summary", default=None)
    p.add_argument("--tokens-json", default=None)
    p.add_argument("--cost-json", default=None)
    p.add_argument("--extra-generation-ms", type=float, default=None)
    p.add_argument(
        "--session",
        default=None,
        help="Proteum session (default: session field in status JSON)",
    )
    args = p.parse_args()

    program_dir = Path(args.program_dir).resolve()
    scripts = Path(__file__).resolve().parent
    data = load_status(status_path(program_dir, args.operator))
    rec = find_mutant(data, args.mutant_id)
    if rec is None:
        print("error: mutant not in status JSON", file=sys.stderr)
        return 1

    session = args.session or data.get("session")
    attempts = rec.get("attempts") or []
    last = attempts[-1] if attempts else {}
    outcome = last.get("outcome") or {}
    fn = last.get("function_under_testing")
    scenario_id = last.get("scenario_id")
    rationality = args.rationality_summary or last.get("rationality")
    collateral = [int(x) for x in (outcome.get("collateral_kills") or [])]
    remove: list[int] = []
    equiv_info = None

    def run_finalize(
        mid: int, status: str, killed_by: int | None, summary: str | None
    ) -> None:
        cmd = [
            sys.executable,
            str(scripts / "update_execution_status.py"),
            "finalize-mutant",
            "--program-dir",
            str(program_dir),
            "--operator",
            args.operator,
            "--mutant-id",
            str(mid),
            "--status",
            status,
        ]
        if killed_by is not None:
            cmd += ["--killed-by-mutant-target", str(killed_by)]
        if fn is not None:
            cmd += ["--function", str(fn)]
        if scenario_id is not None:
            cmd += ["--scenario-id", str(scenario_id)]
        if summary:
            cmd += ["--rationality-summary", str(summary)]
        if args.mark_equivalent and mid == args.mutant_id:
            if args.tokens_json:
                cmd += ["--tokens-json", args.tokens_json]
            if args.cost_json:
                cmd += ["--cost-json", args.cost_json]
        if mid == args.mutant_id and args.extra_generation_ms:
            cmd += ["--extra-generation-ms", str(args.extra_generation_ms)]
        subprocess.check_call(cmd)

    if args.mark_equivalent:
        if not session:
            print("error: session required to mark equivalent in Proteum", file=sys.stderr)
            return 1
        er = (args.rationality_summary or "").strip()
        if not er:
            print(
                "error: --rationality-summary is required when marking EQUIVALENT; "
                "explain WHY the mutation may be equivalent (not only that attempts failed).",
                file=sys.stderr,
            )
            return 1
        if summary_too_weak(er):
            print(
                "error: equivalence rationality_summary is too weak or missing semantic "
                "content. Discuss the mutation (Get on: / behaviour), not only the "
                "attempt budget. See skill section 'Equivalence rationality'.",
                file=sys.stderr,
            )
            return 1
        run_finalize(args.mutant_id, "EQUIVALENT", None, rationality)
        equiv_info = mark_equivalent(
            program_dir, session, args.operator, args.mutant_id
        )
        remove.append(args.mutant_id)
    elif outcome.get("target_killed"):
        run_finalize(args.mutant_id, "KILLED", None, rationality)
        remove.append(args.mutant_id)
        note = collateral_rationality(
            str(scenario_id) if scenario_id else None, args.mutant_id
        )
        for cid in collateral:
            # ensure collateral record exists then finalize
            subprocess.check_call(
                [
                    sys.executable,
                    str(scripts / "update_execution_status.py"),
                    "start-mutant",
                    "--program-dir",
                    str(program_dir),
                    "--operator",
                    args.operator,
                    "--mutant-id",
                    str(cid),
                ]
            )
            run_finalize(cid, "KILLED", args.mutant_id, note)
            remove.append(cid)
    else:
        print(
            json.dumps(
                {
                    "mutant_id": args.mutant_id,
                    "finalized": False,
                    "target_killed": False,
                    "collateral_kills": collateral,
                }
            )
        )
        return 0

    if remove:
        subprocess.check_call(
            [
                sys.executable,
                str(scripts / "sync_alive_list.py"),
                "--program-dir",
                str(program_dir),
                "--operator",
                args.operator,
                "--remove-ids",
                ",".join(str(x) for x in remove),
            ]
        )

    print(
        json.dumps(
            {
                "mutant_id": args.mutant_id,
                "finalized": True,
                "removed": remove,
                "equivalent": bool(args.mark_equivalent),
                "equivalent_mark": equiv_info,
            }
        )
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
