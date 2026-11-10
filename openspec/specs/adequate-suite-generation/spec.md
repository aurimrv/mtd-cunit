# adequate-suite-generation

## Purpose

Builds one adequate scenario set per Proteum unit-mutation operator. A scenario is kept only when the original program accepts it and the target mutant dies.

## Requirements

### Requirement: Attempt budget
The system SHALL make one kill attempt per entry in `LLM_GEN_MODELS`. The length of that list MUST be the attempt budget for a mutant.

#### Scenario: Schedule length
- **WHEN** `LLM_GEN_MODELS` contains three model entries
- **THEN** a mutant that stays alive receives at most three kill attempts

### Requirement: Credential source
The system SHALL read `API_KEYS` and `API_URLS` for generation requests. A variable already set in the process environment MUST take precedence over the same name in `.env`.

#### Scenario: Environment wins
- **WHEN** the process environment already defines `API_KEYS` and `.env` defines a different `API_KEYS`
- **THEN** the generation request uses the environment value

#### Scenario: Dotenv fills a missing name
- **WHEN** `API_KEYS` is absent from the process environment and present in `.env`
- **THEN** the generation request uses the `.env` value

### Requirement: Keep rule
The system SHALL keep a scenario in `testset.txt` and in the Proteum session only when `./runner --scenario <id> --capture` exits 0 and the target mutant is Dead.

#### Scenario: Original pass and mutant dies
- **WHEN** capture exits 0 and the target mutant is Dead
- **THEN** the scenario remains in `testset.txt` and in the Proteum session

#### Scenario: Failure rolls the case back
- **WHEN** capture fails or the target mutant stays Alive
- **THEN** the scenario files and testset entries are removed, `tcase -d -x` deletes the Proteum case, and `exemuta -exec` refreshes the mutant mark

### Requirement: Collateral kills
The system SHALL run a kept scenario on the other live mutants of the same operator and SHALL remove from the alive list every mutant that dies.

#### Scenario: Another mutant of the same operator dies
- **WHEN** a kept scenario kills a live mutant other than the target
- **THEN** that mutant is recorded as killed by the target scenario and leaves the alive list

### Requirement: Equivalence mark
The system SHALL mark a mutant possible-equivalent only after every attempt in the budget has left that mutant Alive.

#### Scenario: Budget exhausted
- **WHEN** the target mutant is still Alive after the last attempt
- **THEN** the mutant is marked possible-equivalent and removed from the alive list

### Requirement: Timing records
The system SHALL record `generation_ms` as the LLM call, `execution_ms` as `exemuta -exec`, and `duration_ms` as their sum. An unknown token count or cost MUST be stored as null with source `unavailable`, never as zero.

#### Scenario: Missing provider usage
- **WHEN** the provider response contains no token or cost figures
- **THEN** the status record stores null and source `unavailable`
