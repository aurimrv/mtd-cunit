# Mutation-operator adequate test sets

Current scripts. Attempt count is the length of `LLM_GEN_MODELS` in `.env`.

## Pipeline

```text
prepare-programs.py   programs-c99-with-cunit → programs-c99-clean
                      writes scenario_dispatch.c; empty scenarios and golden
00-create-test-session.sh
                      unit mutants only (muta-gen -u-); inventory from
                      scripts/unit-operators-list.txt
02-run-adequate-suites.sh
                      orders alive lists, compiles runner and runner_instr,
                      runs run_operator.py per operator
clean-programs.sh     drops a session and generated scenarios; keeps sources,
                      scenario_dispatch.c, and a T001 example
```

`prepare-programs.py` and `clean-programs.sh` take `--programs-dir` plus
`--programs-file` or `--program`. `--program` ignores the file.
`00` and `02` require `--programs-file`.

`scripts/integration-operators-list.txt` is reserved for a later integration
run. Neither `00` nor `02` reads it.

## Keep rule

A scenario stays in `testset.txt` and in Proteum only when
`./runner --scenario <id> --capture` exits 0 and the target mutant is Dead.
Otherwise the scenario files are deleted, the id is removed from `testset.txt`
and `testset_<OP>.txt`, then `tcase -d -x` and `exemuta -exec`.

## Time

`generation_ms` is the LLM call. `execution_ms` is `exemuta -exec`.
`duration_ms` is their sum. The suite summary reports `sum_generation_ms`,
`sum_execution_ms`, and `sum_duration_ms`.

## Where the details live

- `scripts/README.md` — command lines
- `.cursor/skills/mutation-operator-adequate-test-set/SKILL.md` — loop and `.env`
- `reference.md` — status JSON
- `llm-gen-models-instructions.md` — schedule and rollback
- `scripts/analysis/README.md` — RQ1–RQ6
