# Spec Delta

## ADDED Requirements

### Requirement: Dispatch compile scripts
Preparation SHALL write `compile_dispatch.txt` with the gcc line that produces `runner`, and `compile_dispatch_instrum.txt` with the gcc line that produces `runner_instr`. It MUST NOT write `compile_cunit.txt` or `compile_cunit_instrum.txt`.

#### Scenario: A new program gets the dispatch compile files
- **WHEN** preparation finishes for a program that had no Proteum session
- **THEN** the program directory contains `compile_dispatch.txt` and `compile_dispatch_instrum.txt` and does not contain `compile_cunit.txt`

## MODIFIED Requirements

### Requirement: Unit sessions
Session creation SHALL read `compile_dispatch.txt`, generate unit mutants with `muta-gen -u-`, and register the executable name `runner`. The gcc line in that file MUST produce `runner`.

#### Scenario: Session executable
- **WHEN** a test session is created for a prepared program
- **THEN** Proteum records `runner` as the executable and the compile line matches `compile_dispatch.txt`

### Requirement: Instrumented compile include
The instrumented compile line in `compile_dispatch_instrum.txt` SHALL include `$PROTEUMIMHOME` on the header search path so `instrument.h` resolves.

#### Scenario: Header search path
- **WHEN** `runner_instr` is compiled from `compile_dispatch_instrum.txt` and `PROTEUMIMHOME` points at the Proteum `bin` directory
- **THEN** the compile finds `instrument.h`
