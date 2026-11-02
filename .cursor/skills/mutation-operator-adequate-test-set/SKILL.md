---
name: mutation-operator-adequate-test-set
description: >-
  Builds one adequate scenario test set per Proteum/IM mutation operator.
  Scenarios live outside the runner. LLM_GEN_MODELS from .env is the kill
  schedule. A case stays in testset.txt only when the original trace passes
  and the target mutant dies. Metrics go in mutants/<OP>_execution_status.json.
disable-model-invocation: true
---

# Mutation-operator adequate test set

Build an adequate test suite **per mutation operator**: for each alive mutant,
ask models listed in `LLM_GEN_MODELS` for one scenario (original and mutated
source in the prompt) until the mutant is KILLED or the schedule is exhausted
and the mutant is marked **possible EQUIVALENT**.

Schedule and rollback: [llm-gen-models-instructions.md](llm-gen-models-instructions.md).

Helpers live in this skill’s `scripts/`. Always use them for status JSON and
alive-list updates so metrics stay consistent.

## Configuration (`.env`)

```bash
LLM_GEN_MODELS=openai/gpt-4o-mini,openai/gpt-4o-mini
API_KEYS=sk-or-v1-...
API_URLS=https://openrouter.ai/api/v1
LLM_EQUIV_MODEL=openai/gpt-4o-mini
```

| Variable | Role |
|----------|------|
| `LLM_GEN_MODELS` | Comma-separated model ids; **length = attempt budget** |
| `API_KEYS` | Length `1` (shared) or match `LLM_GEN_MODELS` |
| `API_URLS` | OpenAI-compatible base URL(s); same length rule |
| `LLM_EQUIV_MODEL` | Model for equivalence rationality after failures |
| `DOTENV_PATH` | Optional absolute path to `.env` |

Copy from repo `.env.example`. Never commit `.env` or log raw keys.

## Prerequisites

- `PROTEUMIMHOME` on `PATH`
- Empty program tree from `scripts/prepare-programs.py` (`programs-c99-clean`)
- Session from `scripts/00-create-test-session.sh`
- `scenario_dispatch.c` and `functions.txt` (`02` orders `mutants/<OP>.txt` itself)
- Repo `.env` configured

`test-new -E runner` must match `compile_cunit.txt` (`-o runner`).

## Keep / rollback rules

A scenario stays in `testset.txt` and Proteum **only** if `./runner --scenario <id> --capture` exits 0 **and** the **target** mutant is Dead. Otherwise:

1. Remove the id from `testset.txt` and `testset_<OP>.txt`, and delete the scenario files
2. `tcase -d -x <proteum_index> S_<PROG>`
3. **`exemuta -exec -f ID -t ID`** (refresh kill marks)
4. `muta -l` (expect Alive)

## Algorithm (per operator)

Take the first id still in `mutants/<OP>.txt`. Repeat until that list is empty.

1. `inspect_mutant.py` + original/mutated sources
2. For each `(model, key, url)` from `.env`:
   `propose_kill_case` → `run_attempt` → keep if that mutant dies, else `rollback_attempt`.
   The original capture and `tcase -add` stop after 30 seconds; a scenario that does not finish is discarded.
3. When the scenario is kept, `exemuta -exec` runs it on the other live mutants of this operator. Each one that dies is `KILLED`, with `killed_by_mutant_target` set to the mutant the scenario was written for and `rationality_summary` naming that scenario. Those ids leave the alive list.
4. If the target is still Alive: `LLM_EQUIV_MODEL` writes rationality → mark EQUIVALENT
5. The next target is the first id still in the alive list.  

## How to run

```bash
cp .env.example .env   # edit models + keys + URLs

python3 scripts/prepare-programs.py \
  --programs-dir programs-c99-clean \
  --programs-file /path/to/programs.txt

scripts/00-create-test-session.sh \
  --programs-dir programs-c99-clean \
  --programs-file /path/to/programs.txt

scripts/02-run-adequate-suites.sh \
  --programs-dir programs-c99-clean \
  --programs-file /path/to/programs.txt
```

`02` orders alive lists, compiles both runners, and writes
`mutants/adequate-suite-summary.json` with `sum_generation_ms`,
`sum_execution_ms`, and `sum_duration_ms`. Reset one program with
`scripts/clean-programs.sh --programs-dir programs-c99-clean --program <name>`.

Single operator. Pass `--programs-dir`; without it the script looks in `programs-v1`.

```bash
scripts/diag-run-one-operator.sh \
  --programs-dir programs-c99-clean \
  --program CheckPalindrome --operator u-CRCR --limit 2 --timeout 300
```

### Cursor skill

```text
Apply mutation-operator-adequate-test-set on programs-c99-clean using a
programs file. Load .env. Keep tests only when original OK and the target
mutant dies, then run that test on the other live mutants of the operator.
Otherwise delete the scenario, tcase -d -x, and exemuta -exec.
```

## Equivalence rationality

Exhausting `LLM_GEN_MODELS` is evidence, not the explanation. Require semantic
reasoning (Get on:, why observationally identical, what was tried, residual
doubt). Forbidden: “Alive after N attempts” alone.

## Artifacts

| Path | Role |
|------|------|
| `scenarios/<id>.scenario.json` | Kept scenario (original trace passed and the target died) |
| `golden/<id>.trace` | Original observation for that id |
| `testset.txt` | One scenario id per line; Proteum parameter is `--scenario <id>` |
| `testset_<OP>.txt` | Same ids, kept after the next operator resets `testset.txt` |
| `mutants/<OP>.txt` | Remaining alive IDs |
| `mutants/<OP>_execution_status.json` | Metrics. `generation_ms` is the LLM call, `execution_ms` is `exemuta -exec`, `duration_ms` is their sum |
| `mutants/adequate-suite-summary.json` | Per operator and program: `sum_generation_ms`, `sum_execution_ms`, `sum_duration_ms` |
| `mutants/<OP>_equivalents.txt` | Possible equivalents |

## Scenario runner (`programs-c99-clean`)

Test inputs live in JSON, not in C. One compiled `runner` loads a lowered
steps file and compares a golden trace. Proteum still needs `testset.txt`
with one scenario id per line and `Results:` from the runner.

Prepare the empty corpus once from `programs-c99-with-cunit`. `--program`
prepares one program and ignores `--programs-file`.

```bash
python3 scripts/prepare-programs.py \
  --programs-dir programs-c99-clean \
  --programs-file /path/to/programs.txt

python3 .cursor/skills/mutation-operator-adequate-test-set/scripts/lower_scenario.py \
  --root programs-c99-clean/CheckPalindrome \
  programs-c99-clean/CheckPalindrome/scenarios/T001.scenario.json

cd programs-c99-clean/CheckPalindrome
bash compile_cunit.txt
./runner --scenario T001 --capture   # writes golden/T001.trace
./runner --scenario T001             # exit 0 iff the trace matches
```

`scenario_dispatch.c` calls signatures the generator can parse: `void`,
`int`, `long`, `double`, `float`, `char`, `char *`, arrays of `int` or
`double`, and pointers to a program `struct` or `FILE`. A `typedef` is
followed to that underlying type. A step may `bind` a returned pointer and a
later step passes it as `@name`. `scenario_new_<Type>` allocates a struct the
program does not construct itself. A `char *` parameter named `fname`,
`filename`, `path`, or `file` receives file contents. An unknown `call` fails
the test.
