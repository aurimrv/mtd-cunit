# Scripts

Commands for the Proteum scenario experiment. Run them from the repository root. `PROTEUMIMHOME` must be the Proteum `bin` directory that contains `instrument.h`, and it must be exported in the shell that launches a script. `compile_cunit_instrum.txt` passes that variable to `gcc` as `-I$PROTEUMIMHOME`.

Shared flags:

| Flag | Meaning |
|------|---------|
| `--programs-dir <path>` | Directory with one subdirectory per program. |
| `--programs-file <path>` | Program names, one per line. `#` starts a comment. The path is used as given and is not prefixed with `--programs-dir`. |
| `--program <name>` | One program. When set, `--programs-file` is ignored. Accepted by `prepare-programs.py` and `clean-programs.sh` only. |
| `--project <name>` | One name from `--programs-file`. The other names are not run. Accepted by `02-run-adequate-suites.sh` only. |
| `--operators-list <path>` | Operator rows `OP_CODE,OP_ACRONYM`. Default: `scripts/unit-operators-list.txt`. |

`00-create-test-session.sh` and `02-run-adequate-suites.sh` require `--programs-file`.

## Pipeline

```text
prepare-programs.py          programs-c99-clean → experiment directory
00-create-test-session.sh    Proteum session, unit mutants, mutant inventory
02-run-adequate-suites.sh    adequate scenario set per unit operator
clean-programs.sh            drop a session and generated scenarios
```

`02` orders alive mutants itself. A separate `01` run is optional.

### `prepare-programs.py`

Copies each selected program from `programs-c99-clean` and writes `scenario_dispatch.c`, `compile_cunit.txt`, and `compile_cunit_instrum.txt`. Scenarios, golden traces, and `testset.txt` start empty. A program that already has a Proteum session is left untouched. `functions.txt` is copied with the sources; its names must be the real C function names (`abss` in Calculation).

```bash
python3 scripts/prepare-programs.py \
  --programs-dir programs-v2 \
  --programs-file programs-v2/files-next.txt

python3 scripts/prepare-programs.py \
  --programs-dir programs-v2 \
  --program sum
```

### `00-create-test-session.sh`

Creates one Proteum/IM session per program: compile `runner`, `test-new -E runner`, instrument, compile `runner_instr`, `muta-gen -u-`, initial report, and `mutants/<OP>.txt` plus `mutants/total-mutants-per-operator.csv`. It then builds mutants of the operators in `scripts/dataflow-operators-list.txt` with `exemuta -build-one`. A mutant whose source reports an uninitialized use is appended to `mutants/<OP>_anomalous.txt`, marked with `muta -anomalous`, and removed from `mutants/<OP>.txt`. Trap operators are not on that list. The mutant `.c` and `.o` are deleted either way.

```bash
scripts/00-create-test-session.sh \
  --programs-dir programs-v2 \
  --programs-file programs-v2/files-next.txt
```

`--operators-list` chooses which operator files are written. It does not switch the session to integration mutants. `scripts/integration-operators-list.txt` is reserved and is not read by `00` or `02`.

### `03-mark-dataflow-anomalous.sh`

Post-processes sessions that already exist. It checks only mutants whose operator is in `scripts/dataflow-operators-list.txt`, using the same uninitialized check as `00`. A hit is appended to `mutants/<OP>_anomalous.txt` and passed to `muta -anomalous`. `mutants/<OP>.txt` is not rewritten. An id already in the anomalous file is skipped, so the script can be started again. `muta -anomalous` changes only mutants that are still Alive; Dead and Equivalent hits are still saved in the file.

```bash
scripts/03-mark-dataflow-anomalous.sh \
  --programs-dir programs-v2 \
  --programs-file programs-v2/files-to-anomaly.txt
```

### `01-ordering-alive-mutants.sh`

Rewrites each `mutants/<OP>.txt` in place. `scripts/ordering-alive-mutants.py` does the sort. `02` calls this with `--order ascending` before each program.

```bash
scripts/01-ordering-alive-mutants.sh \
  --programs-dir programs-v2 \
  --programs-file programs-v2/files-next.txt \
  --order ascending
```

`--order` is `ascending` or `descending`.

### `02-run-adequate-suites.sh`

For each program, orders alive lists, compiles `runner` and `runner_instr`, then runs one operator at a time. A scenario stays in `testset.txt` and in Proteum only when `./runner --scenario <id> --capture` exits 0 and the target mutant is Dead. A kept scenario is then run on the other live mutants of that operator. Failures delete the scenario, run `tcase -d -x`, and run `exemuta -exec`.

Requires a repository-root `.env` (or `DOTENV_PATH`). Copy `.env.example` and set `LLM_GEN_MODELS`, `API_KEYS`, and `API_URLS`. The length of `LLM_GEN_MODELS` is the attempt budget. If `API_KEYS` is already exported in the shell, that value wins over `.env`. The generator reads `API_KEYS`, not `OPENROUTER_API_KEY`.

```bash
cp .env.example .env

scripts/02-run-adequate-suites.sh \
  --programs-dir programs-v2 \
  --programs-file programs-v2/files-next.txt

scripts/02-run-adequate-suites.sh \
  --programs-dir programs-v1 \
  --programs-file programs-v1/files.txt \
  --project Calculation
```

Logs: `<prog>/mutants/adequate-run-logs/<OP>.log`. Summary after each operator: `<prog>/mutants/adequate-suite-summary.json` and `.csv`, with `sum_generation_ms` (LLM calls), `sum_execution_ms` (`exemuta -exec`), and `sum_duration_ms` (their sum). Operators that already have a status file and no alive mutants are skipped.

An unknown token count or cost is stored as `null` with `"source": "unavailable"`, never as `0`.

### `clean-programs.sh`

Deletes the Proteum session, generated scenarios, `mutants/` (including `<OP>_anomalous.txt` and `<OP>_equivalents.txt`), and both runner binaries. Sources, `scenario_dispatch.c`, compile lines, and the `T001` example are kept. `testset.txt` is emptied.

```bash
scripts/clean-programs.sh \
  --programs-dir programs-v2 \
  --program sum
```

### `diag-run-one-operator.sh`

Runs one operator with a wall-clock limit. Requires `.env` and an existing session.

```bash
scripts/diag-run-one-operator.sh \
  --programs-dir programs-v2 \
  --program sum \
  --operator u-CRCR \
  --limit 2 \
  --timeout 300
```

Without `--programs-dir` the script looks in `programs-v1`. The log is `<prog>/mutants/adequate-run-logs/diag-<OP>.log`.

## Operator lists

| File | Contents |
|------|----------|
| `unit-operators-list.txt` | Unit operators (`u-*`), rows `OP_CODE,OP_ACRONYM`. Default for `00` and `02`. |
| `integration-operators-list.txt` | Integration operators. Not used by the current unit-only session. |

## Generation engine

`02` calls `run_operator.py` in `.cursor/skills/mutation-operator-adequate-test-set/scripts/`. These are the scripts that engine uses. Run them from the repository root only when you need one step of the loop. `02` is the supported batch entry.

| Script | Role |
|--------|------|
| `run_operator.py` | One operator: propose, run, keep or roll back, then collateral kills. |
| `propose_kill_case.py` | Ask the current model for one scenario. |
| `lower_scenario.py` | Write `scenarios/<id>.steps` from the JSON scenario. |
| `validate_scenario.py` | Check a scenario against the scenario schema. |
| `run_attempt.py` | Capture the original, add the Proteum case, execute the mutant. |
| `rollback_attempt.py` | Delete the scenario, `tcase -d -x`, and `exemuta -exec`. |
| `finalize_after_attempt.py` | Record a kill or a possible equivalent. |
| `inspect_mutant.py` | Show the mutant text used in the prompt. |
| `update_execution_status.py` | Maintain `mutants/<OP>_execution_status.json`. |
| `summarize_status.py` | Write `adequate-suite-summary.json` and `.csv`. |
| `mark_equivalent.py` | Mark one mutant possible-equivalent. |
| `sync_alive_list.py` | Rewrite `mutants/<OP>.txt` from the status file. |
| `scenario_cases.py` | Shared scenario paths, ids, and the 30-second capture limit. |
| `llm_env.py` | Load `LLM_GEN_MODELS`, `API_KEYS`, `API_URLS`, and `LLM_EQUIV_MODEL`. |
| `llm_client.py` | OpenAI-compatible chat request used for OpenRouter. |

Summarize one program:

```bash
python3 .cursor/skills/mutation-operator-adequate-test-set/scripts/summarize_status.py \
  --program-dir programs-v2/sum
```

Lower one scenario by hand:

```bash
python3 .cursor/skills/mutation-operator-adequate-test-set/scripts/lower_scenario.py \
  --root programs-v2/sum \
  programs-v2/sum/scenarios/T001.scenario.json
```

Run that case from the program directory:

```bash
cd programs-v2/sum
./runner --scenario T001 --capture
./runner --scenario T001
```

The first command writes `golden/T001.trace`. The second compares a new run with that file. A pass prints `Results: 1 passed, 0 failed out of 1 total tests`.

Details of the keep loop and the status JSON are in the skill `SKILL.md`, `reference.md`, and `llm-gen-models-instructions.md`.

## Framework runners

`build-framework-runners.py` compiles assertion engines for any dispatch directory. A directory is valid when it contains `scenario_dispatch.c`, `scenarios/`, `golden/`, and `testset.txt`. The scenario ids may come from this study, from KLEE, or from C-MAGUT. A Proteum session is not required.

The four binaries are `runner_cunit`, `runner_unity`, `runner_check`, and `runner_theft`. Each accepts `--scenario <id>` or `--testset <path>`. They call that directory's `scenario_dispatch` and compare the trace with `golden/<id>.trace`. They do not replace `runner`.

```bash
python3 scripts/build-framework-runners.py \
  --program-dir programs-v2/sum

python3 scripts/build-framework-runners.py \
  --programs-dir programs-v2 \
  --program sum

python3 scripts/build-framework-runners.py \
  --programs-dir programs-v2 \
  --programs-file programs-v2/files-next.txt \
  --framework cunit \
  --framework unity
```

`--framework` may be repeated. Omitting it builds all four. A missing framework header or library is printed as `<framework>: failed: ...` and the other frameworks still build. The script exits non-zero when any requested framework fails.

## Analysis

`scripts/analysis/run_rq_analysis.sh` reads `mutants/*_execution_status.json` and writes a CSV, a JSON of test results, and a LaTeX report. RQ definitions and the `PROGRAMS` override are in `scripts/analysis/README.md`.

```bash
scripts/analysis/run_rq_analysis.sh programs-v2 programs-v2/_analysis
```

The helpers are `collect_records.py`, `analyze_rqs.py`, `generate_latex_report.py`, and `operator_categories.py`. The shell script calls the first three. It creates `.venv-analysis` when `pandas`, `numpy`, or `scipy` is missing.

## Dispatch limits that affect generation

`scenario_dispatch.c` records a call's return text and, when the scenario asks, `stdout` and `stderr`. A function that only mutates a buffer the dispatch does not copy back into the return string cannot kill mutants through that call. That applies to the in-place edits in `quicksort`, `MergeSort`, the mutating Heap functions, and `LRS`'s `sort`. `RecursiveSelectionSort` does copy the array back.

Some `functions.txt` entries are not in the dispatch table (`jdate` in `jday-jdate`, `Phi2` in `Gaussian`, and `substr`, `lcp`, and `LRS` in `LRS`). `tcas` reads globals the dispatch does not set. `printPrimes` can fail to terminate when a mutant drops the loop increment; capture then stops at 30 seconds and the scenario is discarded.
