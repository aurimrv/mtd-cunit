## 1. Compile scripts

- [ ] 1.1 Move every `compile_cunit.txt` to `compile_dispatch.txt` and every `compile_cunit_instrum.txt` to `compile_dispatch_instrum.txt` under `programs-c99-clean`, `programs-v1`, and `programs-v2`, leaving the gcc text unchanged
- [ ] 1.2 Make `scripts/prepare-programs.py` write `compile_dispatch.txt` and `compile_dispatch_instrum.txt`
- [ ] 1.3 Make `scripts/00-create-test-session.sh`, `scripts/02-run-adequate-suites.sh`, and `scripts/diag-run-one-operator.sh` read the new filenames
- [ ] 1.4 Make `scripts/build-framework-runners.py` read `compile_dispatch.txt` and still skip any `ts_cunit` path on that line

## 2. Documentation

- [ ] 2.1 Rename the tool to mtd-dispatch in `README.md`, `scripts/README.md`, `.cursor/skills/mutation-operator-adequate-test-set/SKILL.md`, and `openspec/config.yaml`, and point those files at `compile_dispatch.txt` and `compile_dispatch_instrum.txt`
- [ ] 2.2 Leave `runner_cunit`, `--framework cunit`, `programs-c99-with-cunit`, archived changes, and the checkout directory unchanged

## 3. Verification

- [ ] 3.1 From `programs-v2/sum`, `bash compile_dispatch.txt` produces `runner`, and `./runner --scenario u-CRCR-m6-a1` prints `Results: 1 passed, 0 failed out of 1 total tests`
- [ ] 3.2 `scripts/build-framework-runners.py --program-dir programs-v2/sum --framework cunit` reads `compile_dispatch.txt` and writes `runner_cunit`
- [ ] 3.3 A search of `scripts/`, `tool/`, the READMEs, the generation skill, `openspec/config.yaml`, and `openspec/specs/` finds no `compile_cunit`
