# Tasks

## 1. Shared execution API

- [x] 1.1 Move step loading, channel capture, `scenario_dispatch` invocation, and trace formatting from `tool/scenario/scenario_runner.c` into a shared C API under `tool/scenario/`. Verify `runner` for `programs-v2/sum` still passes `--scenario u-CRCR-m6-a1` against the existing golden trace.
- [x] 1.2 Keep `--capture` and the Results line in the Proteum `runner` main. Verify `./runner --scenario <id> --capture` on a temporary copy of one `sum` scenario writes a golden trace and exits 0, and that the original `programs-v2/sum` golden file is unchanged.

## 2. Framework engines

- [x] 2.1 Add `tool/frameworks/runner_cunit.c` that asserts the serialized trace against `golden/<id>.trace` with `CU_ASSERT_STRING_EQUAL`. Verify a matching `sum` scenario exits 0 and a corrupted golden exits non-zero.
- [x] 2.2 Add `tool/frameworks/runner_unity.c` that asserts the same strings with `TEST_ASSERT_EQUAL_STRING`. Verify the same pass and fail pair used for CUnit.
- [x] 2.3 Add `tool/frameworks/runner_check.c` that asserts the same strings with `ck_assert_str_eq`. Verify the same pass and fail pair.
- [x] 2.4 Add `tool/frameworks/runner_theft.c` that replays one steps file per trial and returns failure when the traces differ. Verify a trial uses the steps arguments and exits non-zero when the golden value is changed.

## 3. Builder

- [x] 3.1 Add `scripts/build-framework-runners.py` with `--program-dir`, plus `--programs-dir` and `--program` or `--programs-file`. Verify `python3 scripts/build-framework-runners.py --help` lists those flags and `--framework`.
- [x] 3.2 Link each requested engine with the program's `scenario_dispatch.c` and the shared scenario objects, writing `runner_cunit`, `runner_unity`, `runner_check`, and `runner_theft`. Verify a build in `programs-v2/sum` leaves the existing `runner` binary's behavior intact by rerunning `--scenario u-CRCR-m6-a1`.
- [x] 3.3 Implement `--scenario <id>` and `--testset <path>` on all four runners. Verify `--scenario` runs one id and `--testset testset.txt` runs every id listed there.
- [x] 3.4 When a framework's headers or library are missing, print which framework failed and continue with the others. Verify the script exits non-zero if any requested framework failed and still leaves a successful framework's binary in place.
- [x] 3.5 Build the four runners in a directory that has no Proteum session and whose testset lists `cmagut-sum-1` with a matching steps file and golden trace. Verify `runner_cunit --scenario cmagut-sum-1` executes that scenario and exits 0. Verify the link line does not include `ts_cunit` sources.
- [x] 3.6 Document the builder command, `--program-dir`, and the four binary names in `scripts/README.md`. Verify the documented command matches `--help` and the text says any dispatch directory is a valid input.
