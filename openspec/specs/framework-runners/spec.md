# framework-runners Specification

## Purpose

Builds one C unit-test runner per framework from any directory of dispatch scenarios, steps, and golden traces.

## Requirements
### Requirement: Shared execution
Each framework runner SHALL load `scenarios/<id>.steps`, execute every call through that program's `scenario_dispatch`, and record the channels named in the scenario.

#### Scenario: Dispatch executes the step
- **WHEN** a framework runner runs a scenario whose first step calls a function in `scenario_dispatch`
- **THEN** that function is invoked with the step arguments

#### Scenario: Channels match the scenario
- **WHEN** the scenario observes `return` and does not observe `stdout`
- **THEN** the compared trace includes the return text and omits stdout

### Requirement: Golden assert
Each framework runner SHALL pass a scenario only when the trace of the current execution equals `golden/<id>.trace` in step, channel, and value. The comparison MUST use that framework's assertion mechanism.

#### Scenario: Equal golden passes
- **WHEN** the current trace equals `golden/<id>.trace`
- **THEN** the framework assertion passes

#### Scenario: Different golden fails
- **WHEN** any step, channel, or value differs from `golden/<id>.trace`
- **THEN** the framework assertion fails and the runner exits non-zero

### Requirement: Engines execute dispatch scenarios only
Each framework engine SHALL load `scenarios/<id>.steps` and assert the current trace against `golden/<id>.trace`. The builder MUST NOT compile a legacy harness and MUST NOT select a case as `<function> <test_number>`.

#### Scenario: Legacy sources are not linked
- **WHEN** the program directory also contains `ts_cunit/` or `ts_data/`
- **THEN** the framework binary is linked from `scenario_dispatch.c` and the program sources, and a run uses `--scenario <id>`

### Requirement: Any dispatch corpus
The builder SHALL accept a directory that contains `scenario_dispatch.c`, `scenarios/<id>.steps`, `golden/<id>.trace`, and a testset of those ids. It MUST accept an id that this study did not create. It MUST build when that directory has no Proteum session.

#### Scenario: Suite from another tool
- **WHEN** the testset lists `cmagut-sum-1` and the matching steps and golden files exist
- **THEN** the built runner executes that id through `scenario_dispatch` and compares `golden/cmagut-sum-1.trace`

#### Scenario: Directory without a Proteum session
- **WHEN** the directory has the dispatch files and no Proteum session
- **THEN** the builder still writes the requested framework runners

### Requirement: Four framework engines
The builder SHALL produce a runner for CUnit, a runner for Unity, a runner for Check, and a runner for theft. All four MUST use the same steps files and the same golden files.

#### Scenario: One build emits four executables
- **WHEN** the builder runs in a program directory that has `scenario_dispatch.c` and a non-empty `testset.txt`
- **THEN** the directory contains `runner_cunit`, `runner_unity`, `runner_check`, and `runner_theft`

### Requirement: Selected scenario
Each runner SHALL accept `--scenario <id>` and execute that scenario only.

#### Scenario: Single id
- **WHEN** a framework runner is started with `--scenario <id>`
- **THEN** it executes that scenario and does not execute the other ids in `testset.txt`

### Requirement: Suite from the testset
Each runner SHALL accept `--testset <path>` and execute every scenario id listed in that file, one assertion per id.

#### Scenario: Every listed id runs
- **WHEN** a framework runner is started with `--testset testset.txt`
- **THEN** it executes each id in that file against the matching golden trace

### Requirement: Fixed theft trials
The theft runner SHALL replay each selected scenario as a fixed trial. It MUST NOT generate arguments that are absent from the steps file.

#### Scenario: Arguments come from the steps file
- **WHEN** the theft runner executes a scenario
- **THEN** every call and argument is taken from that scenario's steps file

### Requirement: Proteum executable preserved
The builder MUST NOT replace `runner` or `runner_instr`, and MUST NOT change the Proteum parameter `--scenario <id>`.

#### Scenario: Session executable stays runner
- **WHEN** the builder finishes in a program directory that already has a Proteum session
- **THEN** `runner` is still the session executable and still implements `--scenario <id>`

