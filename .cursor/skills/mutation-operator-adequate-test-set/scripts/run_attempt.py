#!/usr/bin/env python3
"""Run one scenario attempt and record it.

Writes the scenario, captures the original golden trace, and imports
``--scenario <id>`` into Proteum only when that capture exits 0. The caller
keeps the case only when the target mutant is also killed.
"""

from __future__ import annotations

import argparse
import json
import sys
import time
from pathlib import Path
from typing import Any

sys.path.insert(0, str(Path(__file__).resolve().parent))
from _common import (
    alive_path,
    log_line,
    normalize_cost,
    normalize_tokens,
    now_iso,
    parse_muta_listing,
    parse_muta_listings,
    read_alive_ids,
)
from scenario_cases import (
    EXECUTION_TIMEOUT_S,
    build_scenario,
    capture_original,
    discard_scenario,
    install_scenario,
    publish_scenario,
    run,
    run_tty,
    scenario_errors,
)


def count_tcases(program_dir: Path, session: str) -> int:
    cp = run(["tcase", "-l", session], cwd=program_dir)
    return sum(
        1
        for line in (cp.stdout or "").splitlines()
        if line.startswith("Teste Case #") or line.startswith("Test Case #")
    )


def muta_status(program_dir: Path, session: str, mutant_id: int) -> dict[str, Any]:
    cp = run(
        ["muta", "-l", "-f", str(mutant_id), "-t", str(mutant_id), session],
        cwd=program_dir,
    )
    return parse_muta_listing(cp.stdout or "")


def contiguous_ranges(ids: list[int]) -> list[tuple[int, int]]:
    ordered = sorted(set(ids))
    if not ordered:
        return []
    ranges: list[tuple[int, int]] = []
    start = previous = ordered[0]
    for mutant_id in ordered[1:]:
        if mutant_id == previous + 1:
            previous = mutant_id
            continue
        ranges.append((start, previous))
        start = previous = mutant_id
    ranges.append((start, previous))
    return ranges


def sweep_collateral(
    program_dir: Path,
    operator: str,
    session: str,
    target_id: int,
) -> tuple[list[int], float]:
    """Run the current test set on the other live mutants of this operator.

    Returns ids that are now Dead, and the ``exemuta -exec`` wall time.
    The caller has already kept the scenario because ``target_id`` is Dead,
    so a mutant that was still alive and is Dead after this exec was killed
    by that scenario.
    """
    others = [
        mutant_id
        for mutant_id in read_alive_ids(alive_path(program_dir, operator))
        if mutant_id != target_id
    ]
    if not others:
        return [], 0.0
    wanted = set(others)
    killed: list[int] = []
    elapsed = 0.0
    for low, high in contiguous_ranges(others):
        log_line(f"collateral begin {low}-{high}", stream=sys.stderr)
        started = time.perf_counter()
        executed = run_tty(
            [
                "exemuta",
                "-exec",
                "-trace",
                "-f",
                str(low),
                "-t",
                str(high),
                session,
            ],
            cwd=program_dir,
        )
        range_ms = (time.perf_counter() - started) * 1000.0
        elapsed += range_ms
        log_line(
            f"collateral end {low}-{high} exit={executed.returncode} {range_ms:.0f}ms",
            stream=sys.stderr,
        )
        if executed.returncode != 0:
            log_line(
                f"error: collateral exemuta -exec -f {low} -t {high} "
                f"exited {executed.returncode}",
                stream=sys.stderr,
            )
        listed = run(
            ["muta", "-l", "-f", str(low), "-t", str(high), session],
            cwd=program_dir,
        )
        for row in parse_muta_listings(listed.stdout or ""):
            mutant_id = row.get("mutant_id")
            if mutant_id in wanted and row.get("is_dead"):
                killed.append(int(mutant_id))
    return sorted(set(killed)), elapsed


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--program-dir", required=True)
    parser.add_argument("--operator", required=True)
    parser.add_argument("--session", required=True)
    parser.add_argument("--mutant-id", type=int, required=True)
    parser.add_argument("--iteration", type=int, required=True)
    parser.add_argument("--function", required=True)
    parser.add_argument("--scenario-json", required=True)
    parser.add_argument("--rationality", required=True)
    parser.add_argument("--llm-name", default=None)
    parser.add_argument("--tokens-json", default=None)
    parser.add_argument("--cost-json", default=None)
    parser.add_argument(
        "--generation-ms",
        type=float,
        default=None,
        help="Wall clock of the LLM call that produced this scenario",
    )
    parser.add_argument("--skip-record", action="store_true")
    args = parser.parse_args()

    program_dir = Path(args.program_dir).resolve()
    operator = args.operator
    session = args.session
    skill_scripts = Path(__file__).resolve().parent
    body = json.loads(args.scenario_json)
    doc = build_scenario(operator, args.mutant_id, args.iteration, body)
    scenario_id = doc["id"]

    tokens = normalize_tokens(json.loads(args.tokens_json) if args.tokens_json else None)
    cost = normalize_cost(json.loads(args.cost_json) if args.cost_json else None)
    generation_ms = args.generation_ms
    execution_ms = 0.0
    start_time = now_iso()
    validation = {
        "original_runner_exit_code": None,
        "original_runner_ok": False,
        "tcase_add_ok": False,
        "exemuta_exec_ok": False,
    }
    proteum_tcase_index = None
    target_life = None
    target_killed = False
    collateral_kills: list[int] = []
    runner_out = ""

    errors = scenario_errors(program_dir, doc)
    if errors:
        runner_out = "\n".join(errors)
    else:
        install_scenario(program_dir, doc)
        log_line(f"capture begin {scenario_id}", stream=sys.stderr)
        capture_started = time.perf_counter()
        captured = capture_original(program_dir, scenario_id)
        capture_ms = (time.perf_counter() - capture_started) * 1000.0
        validation["original_runner_exit_code"] = captured.returncode
        validation["original_runner_ok"] = captured.returncode == 0
        runner_out = (captured.stdout or "") + (captured.stderr or "")
        if captured.returncode == 124:
            log_line(
                f"capture end {scenario_id} timed out after {EXECUTION_TIMEOUT_S:g}s",
                stream=sys.stderr,
            )
        else:
            log_line(
                f"capture end {scenario_id} exit={captured.returncode} {capture_ms:.0f}ms",
                stream=sys.stderr,
            )
        if not validation["original_runner_ok"]:
            discard_scenario(program_dir, operator, scenario_id)
        else:
            publish_scenario(program_dir, operator, scenario_id)
            before_n = count_tcases(program_dir, session)
            log_line(f"tcase-add begin {scenario_id}", stream=sys.stderr)
            tcase_started = time.perf_counter()
            added = run_tty(
                [
                    "tcase",
                    "-add",
                    "-trace",
                    "-E",
                    "runner",
                    "-EE",
                    "runner_instr",
                    "-p",
                    f"--scenario {scenario_id}",
                    session,
                ],
                cwd=program_dir,
                timeout_s=EXECUTION_TIMEOUT_S,
            )
            tcase_ms = (time.perf_counter() - tcase_started) * 1000.0
            if added.returncode == 124:
                log_line(
                    f"tcase-add end {scenario_id} timed out after {EXECUTION_TIMEOUT_S:g}s",
                    stream=sys.stderr,
                )
            else:
                log_line(
                    f"tcase-add end {scenario_id} exit={added.returncode} {tcase_ms:.0f}ms",
                    stream=sys.stderr,
                )
            after_n = count_tcases(program_dir, session)
            if after_n > before_n:
                proteum_tcase_index = after_n
            if after_n == before_n + 1 and added.returncode == 0:
                validation["tcase_add_ok"] = True
            else:
                runner_out += (added.stdout or "") + (added.stderr or "")
            if validation["tcase_add_ok"]:
                mid = str(args.mutant_id)
                log_line(f"exemuta begin mutant={mid}", stream=sys.stderr)
                exec_started = time.perf_counter()
                executed = run_tty(
                    ["exemuta", "-exec", "-trace", "-f", mid, "-t", mid, session],
                    cwd=program_dir,
                )
                execution_ms = (time.perf_counter() - exec_started) * 1000.0
                validation["exemuta_exec_ok"] = executed.returncode == 0
                log_line(
                    f"exemuta end mutant={mid} exit={executed.returncode} {execution_ms:.0f}ms",
                    stream=sys.stderr,
                )
                status = muta_status(program_dir, session, args.mutant_id)
                target_life = status.get("life")
                target_killed = bool(status.get("is_dead"))
                if target_killed:
                    collateral_kills, sweep_ms = sweep_collateral(
                        program_dir, operator, session, args.mutant_id
                    )
                    execution_ms += sweep_ms
            else:
                discard_scenario(program_dir, operator, scenario_id)

    end_time = now_iso()
    attempt = {
        "iteration": args.iteration,
        "start_time": start_time,
        "end_time": end_time,
        "generation_ms": generation_ms,
        "execution_ms": execution_ms,
        "function_under_testing": args.function,
        "scenario_id": scenario_id,
        "scenario": doc,
        "proteum_tcase_index": proteum_tcase_index,
        "rationality": args.rationality,
        "validation": validation,
        "outcome": {
            "target_life": target_life,
            "target_killed": target_killed,
            "collateral_kills": collateral_kills,
        },
        "tokens": tokens,
        "cost_usd": cost,
        "llm_name": args.llm_name,
    }
    if not args.skip_record:
        attempt_path = (
            program_dir / "mutants" / f".attempt_{operator}_{args.mutant_id}_{args.iteration}.json"
        )
        attempt_path.parent.mkdir(parents=True, exist_ok=True)
        attempt_path.write_text(json.dumps(attempt, indent=2), encoding="utf-8")
        recorded = run(
            [
                sys.executable,
                str(skill_scripts / "update_execution_status.py"),
                "record-attempt",
                "--program-dir",
                str(program_dir),
                "--operator",
                operator,
                "--mutant-id",
                str(args.mutant_id),
                "--attempt-file",
                str(attempt_path),
            ],
            cwd=program_dir,
        )
        if recorded.returncode != 0:
            print(recorded.stderr, file=sys.stderr)
            return recorded.returncode
        attempt_path.unlink(missing_ok=True)

    summary = dict(attempt)
    summary["runner_ok"] = validation["original_runner_ok"]
    if runner_out and not validation["original_runner_ok"]:
        summary["runner_output_tail"] = runner_out[-500:]
    print(json.dumps(summary, indent=2))
    return 0 if validation["original_runner_ok"] else 2


if __name__ == "__main__":
    raise SystemExit(main())
