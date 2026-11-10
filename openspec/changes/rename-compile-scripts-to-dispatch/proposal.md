## Why

The test format is a dispatch scenario and a golden trace. The compile scripts and the project name still say CUnit, which describes the harness this tool no longer generates. The names should match the framework-agnostic dispatch corpus used by Proteum and by the CUnit, Unity, Check, and theft runners.

## What Changes

- **BREAKING** Rename `compile_cunit.txt` to `compile_dispatch.txt` and `compile_cunit_instrum.txt` to `compile_dispatch_instrum.txt`. Preparation writes the new names. Session, generation, diagnostic, and framework-builder scripts read the new names. Existing copies in experiment directories are renamed. The gcc lines stay the same.
- Call the tool mtd-dispatch in the root README, `scripts/README.md`, the generation skill, and `openspec/config.yaml`.
- Leave `runner`, `runner_instr`, `--scenario <id>`, the golden format, and the keep rule unchanged.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `program-preparation`: The session compile line is the file `compile_dispatch.txt`, and the instrumented compile line is `compile_dispatch_instrum.txt`.

## Impact

- `scripts/prepare-programs.py`, `scripts/00-create-test-session.sh`, `scripts/02-run-adequate-suites.sh`, `scripts/diag-run-one-operator.sh`, and `scripts/build-framework-runners.py`.
- On-disk compile scripts under `programs-c99-clean`, `programs-v1`, and `programs-v2`.
- Root README, `scripts/README.md`, `.cursor/skills/mutation-operator-adequate-test-set/SKILL.md`, and `openspec/config.yaml`.
- `runner_cunit` and the framework id `cunit` stay. They name the CUnit assertion engine. `programs-c99-with-cunit` stays. It is still the source corpus that contains the old harnesses. Archived changes are not rewritten. The checkout directory and the git remote are not renamed.
