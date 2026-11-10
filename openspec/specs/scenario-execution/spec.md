# scenario-execution

## Purpose

Executes one scenario against a C program through a shared dispatch table and compares the observation with the golden trace captured from the original program.

## Requirements

### Requirement: Scenario files
The system SHALL load a scenario from `scenarios/<id>.steps` and SHALL read its oracle from `golden/<id>.trace`.

#### Scenario: Steps file selects the calls
- **WHEN** the runner is invoked with `--scenario <id>`
- **THEN** it loads `scenarios/<id>.steps` and executes those calls in order

#### Scenario: Missing steps fail the case
- **WHEN** `scenarios/<id>.steps` cannot be loaded
- **THEN** the runner prints a failed Results line and exits non-zero

### Requirement: Dispatch table
The system SHALL execute each call by passing its name and named arguments to `scenario_dispatch`. An unknown call MUST fail the scenario.

#### Scenario: Known function runs
- **WHEN** a step names a function implemented in `scenario_dispatch`
- **THEN** that C function is called with the step arguments

#### Scenario: Unknown function fails
- **WHEN** a step names a function absent from `scenario_dispatch`
- **THEN** the scenario fails

### Requirement: Observation channels
The system SHALL record only the channels named in the scenario. The supported channels are `return`, `stdout`, and `stderr`.

#### Scenario: Return channel
- **WHEN** the scenario observes `return`
- **THEN** the trace contains the text written by `scenario_dispatch` for that step

#### Scenario: Printed output is captured
- **WHEN** the scenario observes `stdout` and the program prints during the call
- **THEN** that text is stored in the trace and is not left on the terminal as the verdict

### Requirement: Golden comparison
Without `--capture`, the system SHALL pass the scenario only when the current trace equals `golden/<id>.trace` in step, channel, and value.

#### Scenario: Equal trace passes
- **WHEN** the current trace matches the golden trace
- **THEN** the runner prints `Results: 1 passed, 0 failed out of 1 total tests` and exits 0

#### Scenario: Different trace fails
- **WHEN** any step, channel, or value differs from the golden trace
- **THEN** the runner prints `Results: 0 passed, 1 failed out of 1 total tests` and exits non-zero

### Requirement: Original capture
With `--capture`, the system SHALL write the current trace to `golden/<id>.trace` and SHALL pass when that write succeeds.

#### Scenario: Capture writes the oracle
- **WHEN** the runner is invoked with `--scenario <id> --capture` and execution succeeds
- **THEN** `golden/<id>.trace` contains the observed trace and the Results line reports a pass

### Requirement: Proteum invocation
The Proteum session SHALL execute the original program as `runner` and the instrumented program as `runner_instr`, with the parameter `--scenario <id>`.

#### Scenario: Stored test parameter
- **WHEN** a kept scenario is added to the Proteum session
- **THEN** the stored parameter is `--scenario <id>` and the executable name is `runner`
