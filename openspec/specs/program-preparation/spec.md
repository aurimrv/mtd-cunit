# program-preparation

## Purpose

Copies selected C programs into an experiment directory and gives each program the dispatch table, compile lines, and empty scenario store required before a Proteum session.

## Requirements

### Requirement: Source copy
The system SHALL copy a selected program from `programs-c99-with-cunit` into the directory given by `--programs-dir`, including its C sources and `functions.txt`.

#### Scenario: One program is prepared
- **WHEN** preparation is run with `--program <name>` and that program has no Proteum session in the destination
- **THEN** the destination contains that program's sources, `functions.txt`, and `scenario_dispatch.c`

#### Scenario: Existing session is left in place
- **WHEN** the destination program already has a Proteum session
- **THEN** preparation does not replace that program

### Requirement: Empty scenario store
The system SHALL create an empty scenario store for a newly prepared program. `testset.txt` MUST start empty.

#### Scenario: No generated cases yet
- **WHEN** preparation finishes for a program that had no session
- **THEN** `testset.txt` is empty and no golden trace has been captured

### Requirement: Function names
`functions.txt` SHALL list the C function names that Proteum mutates. Each listed name MUST be the function's name in the source.

#### Scenario: Absolute-value function
- **WHEN** the Calculation program is prepared
- **THEN** `functions.txt` lists `abss` for the absolute-value function

### Requirement: Unit sessions
Session creation SHALL generate unit mutants with `muta-gen -u-` and SHALL register the executable name `runner`.

#### Scenario: Session executable
- **WHEN** a test session is created for a prepared program
- **THEN** Proteum records `runner` as the executable and the compile line matches `compile_cunit.txt`

### Requirement: Instrumented compile include
The instrumented compile line SHALL include `$PROTEUMIMHOME` on the header search path so `instrument.h` resolves.

#### Scenario: Header search path
- **WHEN** `runner_instr` is compiled and `PROTEUMIMHOME` points at the Proteum `bin` directory
- **THEN** the compile finds `instrument.h`
