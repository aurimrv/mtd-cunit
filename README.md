# mtd-cunit

Experiment for mutation-operator-adequate test sets of C programs. Proteum/IM generates unit mutants. Scenarios live in files, and `scenario_dispatch.c` is the call table that runs them. The oracle is a golden trace captured from the original program.

Documentation is American English. Current behavior and proposed work are in `openspec/`.

## Directory contents

| Path | Contents |
|------|----------|
| `programs-c99-with-cunit/` | Original C sources and the legacy CUnit harnesses (`ts_cunit/`, CSV oracles). Source for preparation. |
| `programs-c99-clean/` | Prepared tree with dispatch tables. Used as a clean experiment directory. |
| `programs-v1/` | Earlier Proteum inventory and generation runs. |
| `programs-v2/` | Active collection. One subdirectory per program. |
| `tool/scenario/` | `scenario_runner.c` and `scenario_program.h`, compiled into each program's `runner`. |
| `tool/README.md` | Host machine, compiler, and Proteum install notes. |
| `scripts/` | Pipeline that prepares programs, creates sessions, generates suites, and analyzes results. See `scripts/README.md`. |
| `scripts/analysis/` | RQ1–RQ6 statistics and the LaTeX report. See `scripts/analysis/README.md`. |
| `.cursor/skills/mutation-operator-adequate-test-set/` | Per-operator generation loop called by `scripts/02-run-adequate-suites.sh`. |
| `openspec/` | Specs for the current tool and the open change for framework runners. See `openspec/README.md`. |
| `.env.example` | Model, key, and URL names. Copy to `.env`. `.env` is not committed. |

A program directory that has been through a session holds the C sources, `functions.txt`, `scenario_dispatch.c`, `compile_cunit.txt`, `compile_cunit_instrum.txt`, `scenarios/`, `golden/`, `testset.txt`, and `mutants/`. Proteum session files are `S_<program>.*`. The original executable is `runner`. The instrumented executable is `runner_instr`.

## Pipeline

From the repository root, with `PROTEUMIMHOME` pointing at the Proteum `bin` directory that contains `instrument.h`:

```bash
python3 scripts/prepare-programs.py \
  --programs-dir programs-v2 \
  --programs-file programs-v2/files-next.txt

scripts/00-create-test-session.sh \
  --programs-dir programs-v2 \
  --programs-file programs-v2/files-next.txt

scripts/02-run-adequate-suites.sh \
  --programs-dir programs-v2 \
  --programs-file programs-v2/files-next.txt
```

Command details, flags, and the generation scripts are in `scripts/README.md`.

## OpenSpec

`openspec/specs/` describes scenario execution, adequate-suite generation, and program preparation as they work today. `openspec/changes/add-framework-runners/` proposes CUnit, Unity, Check, and theft runners that reuse the dispatch scenarios and golden traces. The Proteum `runner` stays the session executable.
