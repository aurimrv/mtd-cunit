# Experiment scripts

Shared CLI flags:

| Flag | Meaning |
|------|---------|
| `--programs-dir <path>` | Root directory containing one subdirectory per program |
| `--programs-file <path>` | Text file with program directory names (one per line; `#` comments allowed) |
| `--operators-list <path>` | Optional mutation-operator list (default: `scripts/unit-operators-list.txt`) |

`--programs-file` is used as given (relative to CWD or absolute). It is **not**
automatically prefixed with `--programs-dir`.

`--program <name>` selects one program and ignores `--programs-file`.
Only `prepare-programs.py` and `clean-programs.sh` accept it.
`00-create-test-session.sh` and `02-run-adequate-suites.sh` require `--programs-file`.

---

## `prepare-programs.py`

Copies programs out of `programs-c99-with-cunit` into an empty experiment
directory and writes each program's `scenario_dispatch.c`. Run it once, before
`00-create-test-session.sh`. Scenarios, golden traces, and `testset.txt` start
empty. A program that already has a Proteum session is left untouched.

Six programs have no callable signature, so every scenario call fails:
`boundedQueue`, `checkIt`, `print_tokens2`, `Queue`, `RecursiveSelectionSort`,
and `twoPred`.

```bash
python3 scripts/prepare-programs.py \
  --programs-dir programs-c99-clean \
  --programs-file /path/to/programs.txt

python3 scripts/prepare-programs.py \
  --programs-dir programs-c99-clean \
  --program sum
```

---

## `clean-programs.sh`

Deletes a Proteum session, generated scenarios, and `equivalents_<OP>.txt` for the selected programs.
Sources, `scenario_dispatch.c`, compile lines, and a `T001` example are kept.
`testset.txt` is emptied.

```bash
scripts/clean-programs.sh \
  --programs-dir programs-c99-clean \
  --program sum
```

---

## `00-create-test-session.sh`

Creates a Proteum/IM test session per program: compile original and instrumented
code, generate unit mutants, write the initial report, and inventory mutant IDs
per operator.

```bash
scripts/00-create-test-session.sh \
  --programs-dir programs-c99-clean \
  --programs-file /path/to/programs.txt
```

Uses `test-new -E runner` matching `compile_cunit.txt` (`-o runner`).
Mutants are unit operators (`muta-gen -u-`). `--operators-list` only decides
which `mutants/<OP>.txt` files are written. The default list is
`scripts/unit-operators-list.txt`. `integration-operators-list.txt` is kept for
a later integration run and is not read by `00` or `02`.

---

## `01-ordering-alive-mutants.sh`

Reorders mutant IDs in each `mutants/<OP>.txt` in place. `02` runs this itself
with `--order ascending` before each program, so a separate call is optional.

```bash
scripts/01-ordering-alive-mutants.sh \
  --programs-dir programs-c99-clean \
  --programs-file /path/to/programs.txt \
  --order ascending
```

---

## Operator list files

| File | Contents |
|------|----------|
| `unit-operators-list.txt` | Unit operators (`u-*`), rows `OP_CODE,OP_ACRONYM`. Default for `00` and `02` |
| `integration-operators-list.txt` | Integration operators. Not used by the current unit-only session |

---

## `02-run-adequate-suites.sh`

Batch driver: for each program/operator with alive mutants, runs
`run_operator.py` using `.env` (`LLM_GEN_MODELS`, `API_KEYS`, `API_URLS`).

```bash
cp .env.example .env   # set models + keys + URLs

scripts/02-run-adequate-suites.sh \
  --programs-dir programs-c99-clean \
  --programs-file /path/to/programs.txt
```

Requires sessions from `00` and a repo-root `.env`. For each program it orders
alive lists, compiles `runner` and `runner_instr`, then runs `run_operator.py`.
Per operator: clear Proteum test cases, then keep a scenario only when the
original trace passes and the target mutant dies. Logs go under
`<prog>/mutants/adequate-run-logs/`.

The summary written after each operator is
`<prog>/mutants/adequate-suite-summary.json` (and `.csv`). It includes
`sum_generation_ms` (LLM calls), `sum_execution_ms` (`exemuta -exec`), and
`sum_duration_ms` (their sum).

```bash
python3 .cursor/skills/mutation-operator-adequate-test-set/scripts/summarize_status.py \
  --program-dir programs-c99-clean/CheckPalindrome
```

---

## `diag-run-one-operator.sh`

Smoke one program/operator (requires `.env`):

```bash
scripts/diag-run-one-operator.sh \
  --programs-dir programs-c99-clean \
  --program CheckPalindrome --operator u-CRCR --limit 2 --timeout 300
```

Without `--programs-dir` the script looks in `programs-v1`.

---

## Skill: mutation-operator-adequate-test-set

`.cursor/skills/mutation-operator-adequate-test-set/`

| Config | Role |
|--------|------|
| `.env` → `LLM_GEN_MODELS` | Models for successive kill attempts |
| `.env` → `API_KEYS` / `API_URLS` | Length 1 or match models |
| `.env` → `LLM_EQUIV_MODEL` | Equivalence rationality |

Ask Cursor:

```text
Apply mutation-operator-adequate-test-set on programs-c99-clean with a
programs file. Use .env. Keep tests only when original OK and target killed;
then run that test on the other live mutants of the operator. On failure
delete the scenario, tcase -d -x, then exemuta -exec.
```

Details: skill `SKILL.md`, `reference.md`, `llm-gen-models-instructions.md`.

**Metrics:** unknown token/cost → `null` + `"source": "unavailable"` — never `0`.

Git history marker for the pre-LLM experiment: tag `no-llm-support`.

---

## Research-question analysis (`scripts/analysis/`)

```bash
scripts/analysis/run_rq_analysis.sh programs-c99-clean programs-c99-clean/_analysis
```

The script's own defaults are `programs-v1` and
`PROGRAMS=boundedQueue,cal,UnixCal`. Pass the directory that holds the status
JSON you want to analyse, and set `PROGRAMS` to a comma-separated subset when
you do not want those three names.
