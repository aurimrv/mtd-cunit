# Reference: operator-adequate status JSON and conventions

## Status JSON path

`mutants/<OP_ACRONYM>_execution_status.json` — one file per operator per program.

## Schema (`schema_version`: 1)

```json
{
  "schema_version": 1,
  "program": "CheckPalindrome",
  "operator": "u-CRCR",
  "session": "S_CheckPalindrome",
  "llm_gen_models": ["gpt-4o-mini", "gpt-4o-mini"],
  "max_attempts": 2,
  "llm_equiv_model": "gpt-4o-mini",
  "created_at": "2026-10-17T21:00:00.000000000+01:00",
  "updated_at": "2026-10-17T21:10:00.000000000+01:00",
  "mutants": [
    {
      "mutant_number": 823,
      "status": "KILLED",
      "killed_by_mutant_target": null,
      "function_under_testing": "isPalindrome",
      "scenario_id": "u-CRCR-m14-a1",
      "rationality_summary": "Non-palindrome input returns 0; the mutated comparison returns 1.",
      "initial_time": "2026-10-17T21:01:00.000000000+01:00",
      "end_time": "2026-10-17T21:02:00.000000000+01:00",
      "generation_ms": 4200.0,
      "execution_ms": 1800.0,
      "duration_ms": 6000.0,
      "number_of_iterations": 1,
      "attempts": [
        {
          "iteration": 1,
          "start_time": "2026-10-17T21:01:00.000000000+01:00",
          "end_time": "2026-10-17T21:02:00.000000000+01:00",
          "generation_ms": 4200.0,
          "execution_ms": 1800.0,
          "duration_ms": 6000.0,
          "function_under_testing": "isPalindrome",
          "scenario_id": "u-CRCR-m14-a1",
          "proteum_tcase_index": 1,
          "scenario": {
            "id": "u-CRCR-m14-a1",
            "steps": [{"call": "isPalindrome", "args": {"s": "ab"}}],
            "observe": ["return"]
          },
          "rationality": "ab is not a palindrome; the mutated scan reports that it is.",
          "validation": {
            "original_runner_exit_code": 0,
            "original_runner_ok": true,
            "tcase_add_ok": true,
            "exemuta_exec_ok": true
          },
          "outcome": {
            "target_life": "Dead",
            "target_killed": true,
            "collateral_kills": []
          },
          "tokens": {
            "input": 540,
            "output": 120,
            "total": 660,
            "cached": 0,
            "reasoning": 0,
            "source": "provider"
          },
          "cost_usd": {
            "input": 0.00012,
            "output": 0.00008,
            "total": 0.0002,
            "source": "provider"
          },
          "llm_name": "gpt-4o-mini"
        }
      ],
      "tokens_total": {
        "input": null,
        "output": null,
        "total": null,
        "cached": null,
        "reasoning": null,
        "source": "unavailable"
      },
      "cost_usd_total": {
        "input": null,
        "output": null,
        "total": null,
        "source": "unavailable"
      }
    }
  ]
}
```

`generation_ms` is the wall clock of the LLM call that proposed the scenario. `execution_ms` is the wall clock of `exemuta -exec` for that attempt, including the follow-up exec of the other live mutants of the same operator once the target is Dead. `duration_ms` is their sum. Several attempts add up. Inspecting the mutant, capturing the original trace, `tcase -add`, and `muta -l` are outside both counters. A collateral mutant does not repeat that exec time. The suite summary reports `sum_generation_ms`, `sum_execution_ms`, and `sum_duration_ms`.

### Status values

| `status` | Meaning |
|----------|---------|
| `KILLED` | Proteum life is Dead (or treated as killed) |
| `EQUIVALENT` | Possible equivalent after `LLM_GEN_MODELS` is exhausted. Stored in `mutants/<OP>_equivalents.txt` and registered with `muta -equiv`. **`rationality_summary` must be semantic** (see SKILL.md), not merely “survived N attempts”. |
| `ALIVE` | Work in progress |
| `UNKNOWN` | Could not determine |

### Equivalence `rationality_summary` checklist

Must include: (1) what the mutation changes, (2) why behaviour may match the
original on reachable / expressible behaviours, (3) how prior attempts relate
to that theory, (4) residual doubt. Must **not** be only “still alive after N attempts”.

### Collateral

After the target `X` is Dead and the scenario stays in the session, that same test set is executed on the other live mutants of the operator. Mutant `Y` was alive before this scenario was added, so a Dead result is this scenario's kill.

- `Y.status` = `KILLED`
- `Y.killed_by_mutant_target` = `X`
- `Y.function_under_testing` / `scenario_id` = the attempt that killed it
- `Y.rationality_summary` = `Killed by scenario <id> generated for mutant X.`
- `Y.attempts` may be empty; `generation_ms` and `execution_ms` stay null so the sweep is counted once, on `X`
- Attempt on `X` lists `Y` in `outcome.collateral_kills`
- `Y` is removed from `mutants/<OP>.txt` before the next target is chosen

### Token / cost aggregation

`tokens_total` / `cost_usd_total` on a mutant:

- Sum numeric attempt fields when **every** contributing attempt has `source != "unavailable"` and non-null values
- Otherwise `null` with `"source": "unavailable"` or `"source": "partial"` if some attempts reported and some did not

Never coerce missing values to `0`.

## Scenario / testset conventions

- `scenarios/<id>.scenario.json` — the edited scenario (`id`, `steps`, `observe`)
- `scenarios/<id>.steps` — lowered form the runner executes
- `golden/<id>.trace` — channels captured from the original program
- `testset.txt` — one scenario id per line, matching the live Proteum session
- `testset_<OP>.txt` — the same ids for that operator, kept when the next operator clears `testset.txt`
- Runner: `./runner --scenario <id>` (add `--capture` to write the golden trace)
- Proteum import parameter: `--scenario <id>`
- Compared channels: `return`, `stdout`, `stderr`

## `muta -l` status parsing

Typical lines:

```text
MUTANT # 823
	Status Alive Active
	Causa Mortis: None - Test Case -1
```

After kill:

```text
	Status Dead Active
	Causa Mortis: ... - Test Case N
```

`_common.parse_muta_listing` maps the life token after `Status` to
`Alive` | `Dead` | `Anomalous` | `Unknown`. `parse_muta_listings` returns one
dict per `MUTANT #` block.

Treat **`Dead` as killed**. `Anomalous` means Proteum failed to produce an
executable (often `-E` / `-o` name mismatch in the session). Do **not** invent
more tests for a true compile anomaly; fix the session and re-run. If a mutant
flips to Anomalous mid-run after a broken `exemuta -exec` (e.g. missing TTY),
clear with `muta -nanomalous -f ID -t ID S_<P>` after fixing the environment,
then re-exec.

## Proteum select / exec

```bash
exemuta -select -all 0.0 -u-CRCR 1.0 S_CheckPalindrome
exemuta -build-view -x 14 S_CheckPalindrome
# reads muta14_S_CheckPalindrome (and .c twin)
exemuta -exec -trace -f 14 -t 14 S_CheckPalindrome
muta -l -f 14 -t 14 S_CheckPalindrome
```

## Attempt budget: `LLM_GEN_MODELS`

Configure in repo-root `.env` (see llm-gen-models-instructions.md):

```bash
LLM_GEN_MODELS=model_a,model_b,model_a
API_KEYS=key_for_all
API_URLS=https://api.example.com/v1
LLM_EQUIV_MODEL=model_a
```

- `LLM_GEN_MODELS` **length** = number of kill attempts per mutant.
- `API_KEYS` / `API_URLS`: length **1** (broadcast) or **same length** as models.
- Status JSON stores `llm_gen_models` / `max_attempts`; each attempt records `llm_name`.
  Never store raw API keys.

## Keep / rollback rules

A scenario stays in `testset.txt` and in the Proteum session only if:

1. `./runner --scenario <id> --capture` exits 0 within 30 seconds, and
2. `muta -l` shows the **target** mutant Dead after `exemuta -exec`.

The golden capture and `tcase -add` each have a 30-second wall-clock limit (`EXECUTION_TIMEOUT_S`). A scenario that does not finish is discarded and the next attempt starts. Operator progress lines, proposal, capture, `tcase`, `exemuta`, rollback, and the `02` stage lines are prefixed with an ISO timestamp.

The kept test case is then executed on the other live mutants of that operator. Those that die are removed from the alive list and are not given a scenario of their own.

Otherwise:

1. Remove the id from `testset.txt` and `testset_<OP>.txt`, and delete `scenarios/<id>.*` plus `golden/<id>.trace`.
2. `tcase -d -x <proteum_tcase_index> S_<PROG>`
3. **`exemuta -exec -f <id> -t <id> S_<PROG>`** — required so kill marks match the suite after deletion.
4. Re-check `muta -l` (expect Alive before the next attempt).

## Proteum delete + re-exec

```bash
tcase -d -x <proteum_index> S_<PROG>
exemuta -exec -trace -f <mutant_id> -t <mutant_id> S_<PROG>
muta -l -f <mutant_id> -t <mutant_id> S_<PROG>
```
