# OpenSpec

American English specs for this repository. The workflow schema is `spec-driven` (`openspec/config.yaml`).

## Contents

| Path | Role |
|------|------|
| `config.yaml` | Project context and artifact rules injected into later OpenSpec commands. |
| `specs/scenario-execution/spec.md` | How `runner` loads a scenario, calls `scenario_dispatch`, and compares the golden trace. |
| `specs/adequate-suite-generation/spec.md` | Attempt budget, `.env` precedence, the keep rule, collateral kills, and timing fields. |
| `specs/program-preparation/spec.md` | Copying a program, the empty scenario store, `functions.txt` names, and the unit session. |
| `changes/add-framework-runners/` | Proposal to build CUnit, Unity, Check, and theft runners on the same dispatch corpus. |

`specs/` is the current behavior. A change under `changes/` is proposed work. It becomes part of `specs/` only after it is implemented and archived.

## The open change

`changes/add-framework-runners/` contains:

| File | Role |
|------|------|
| `.openspec.yaml` | Change metadata (`schema: spec-driven`). |
| `proposal.md` | Why the runners are needed and what stays unchanged. |
| `specs/framework-runners/spec.md` | Delta requirements for the new capability. |
| `design.md` | Shared execution API, four engines, and the builder script. |
| `tasks.md` | Implementation checklist. Not started. |

The Proteum executable remains `runner`. Framework binaries proposed there are `runner_cunit`, `runner_unity`, `runner_check`, and `runner_theft`.

## Check the specs

From the repository root:

```bash
openspec validate --all --strict --no-interactive
```
