## Context

Preparation writes `compile_cunit.txt` and `compile_cunit_instrum.txt`. Session creation, adequate-suite generation, the one-operator diagnostic, and the framework builder read those names. The gcc lines already compile `scenario_runner.c` and `scenario_dispatch.c` into `runner` and `runner_instr`. The CUnit name is left over from the harness this tool no longer emits.

## Goals / Non-Goals

**Goals:**

- One pair of filenames, `compile_dispatch.txt` and `compile_dispatch_instrum.txt`, used by preparation and by every script that compiles a program.
- The same gcc text as today, including `-o runner`, `-o runner_instr`, and `-I$PROTEUMIMHOME` on the instrumented line.
- Docs and the OpenSpec context that call the tool mtd-cunit call it mtd-dispatch.

**Non-Goals:**

- Renaming `runner_cunit`, the builder flag `--framework cunit`, or the libcunit link. Those name the CUnit assertion engine.
- Renaming `programs-c99-with-cunit`. That directory still holds the legacy harness sources preparation copies from.
- Moving the checkout directory or the git remote.
- Rewriting archived changes, Proteum session files, the golden format, or the keep rule.
- Keeping a reader that still accepts `compile_cunit.txt`.

## Decisions

1. **Underscore filenames.** The new files are `compile_dispatch.txt` and `compile_dispatch_instrum.txt`.
   Alternative: `compile-dispatch.txt`, matching the hyphenated phrase. The rest of this tree uses underscores (`scenario_dispatch.c`, `compile_cunit.txt`). Underscores keep one convention.

2. **Rename the bytes, do not regenerate them.** Each existing `compile_cunit.txt` is moved to `compile_dispatch.txt`, and each `compile_cunit_instrum.txt` is moved to `compile_dispatch_instrum.txt`. The file contents stay byte-for-byte. A Proteum session already stored the gcc line at creation time, so the session does not need to be recreated.
   Alternative: run preparation again. Preparation skips a program that already has a session, so it would not refresh those directories.

3. **The display name is mtd-dispatch.** The root README title, `scripts/README.md`, the generation skill, and `openspec/config.yaml` use that name. The checkout path stays `mtd-cunit` because moving it would break the open workspace and is not something the scripts control.
   Alternative: rename the directory in this change. That is a filesystem move outside the tool, so it stays out.

4. **Search excludes the engine and the source corpus.** A leftover `compile_cunit` string is a miss in scripts, `tool/`, the READMEs, the generation skill, `openspec/config.yaml`, and live specs. `runner_cunit`, `--framework cunit`, `programs-c99-with-cunit`, and `openspec/changes/archive/` are expected to keep the older word.

## Risks / Trade-offs

- [A generation batch is reading `compile_cunit.txt` while the files are renamed] → Apply this change when `02-run-adequate-suites.sh` is not running. The rename is a move of two filenames per program.
- [A hand-written note outside the repo still says `compile_cunit.txt`] → The gcc line is unchanged, so the command still works after the operator uses the new filename.
- [The checkout folder is still named mtd-cunit] → Docs say mtd-dispatch and state that the directory name is unchanged.

## Migration Plan

Move the two compile files in `programs-c99-clean`, `programs-v1`, and `programs-v2`. Point preparation and the four readers at the new names. Update the docs and the `program-preparation` spec. Rollback is the reverse move plus restoring the old names in the scripts.

## Open Questions

None.
