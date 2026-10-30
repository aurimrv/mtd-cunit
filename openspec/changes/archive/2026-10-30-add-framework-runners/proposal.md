# Proposal

## Why

Dispatch scenarios and golden traces are the shared test format. Comparing C unit-test frameworks on memory, processor, and energy requires a runner per framework that executes any suite in that format, whether this study, the KLEE exporter, or C-MAGUT wrote it. Building those runners by hand would fork the call table and the oracle.

## What Changes

- Add a builder that compiles one runner per framework from any directory that contains `scenario_dispatch.c`, `scenarios/<id>.steps`, `golden/<id>.trace`, and a `testset.txt` of those scenario ids. The scenario id may come from this study, from KLEE, or from C-MAGUT.
- Support CUnit, Unity, Check, and theft as assertion engines over dispatch scenarios. Unity is the framework referred to as Unit. The theft runner replays the saved scenarios as fixed trials and does not generate new inputs. These engines do not load a legacy harness, a case CSV, or a `<function> <test_number>` selector.
- Keep the Proteum executables `runner` and `runner_instr`, the `--scenario <id>` parameter, and the keep rule unchanged.
- Leave resource measurement for a later change. This change only makes the runners buildable and executable on the dispatch corpus.

## Capabilities

### New Capabilities

- `framework-runners`: Build and run CUnit, Unity, Check, and theft executors for any dispatch suite. Each executor calls that suite's `scenario_dispatch` and asserts the current trace against `golden/<id>.trace`.

### Modified Capabilities

## Impact

- New builder script under `scripts/` and shared execution code under `tool/scenario/`.
- Each selected dispatch directory gains `runner_cunit`, `runner_unity`, `runner_check`, and `runner_theft`. A Proteum session is optional.
- Build dependencies: libcunit, Unity, libcheck, and theft, used only by those runners.
- No change to Proteum sessions, `testset.txt` generation, or `programs-v2` results already collected.
