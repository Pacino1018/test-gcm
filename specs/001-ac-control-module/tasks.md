# Tasks: Vehicle Air Conditioning Control Module

**Input**: Design documents from `/specs/001-ac-control-module/`

**Prerequisites**: plan.md, spec.md, research.md, data-model.md, contracts/, quickstart.md

**Tests**: Google Test unit tasks and CANoe HIL tasks are included. Tests are written before
implementation and remain adjacent to their owning user story.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Can run in parallel (different files, no dependencies)
- **[Story]**: Maps to a user story in spec.md
- **depends on**: Lists predecessor task IDs

---

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Initialize the C++17/AUTOSAR project environment.

- [X] T001 Create the source, test, configuration, and contract directories in `src/ac/`, `src/autosar/`, `src/hmi/`, `tests/unit/ac/`, `tests/integration/canoe/`, and `config/`
- [X] T002 [P] Create the C++17 build configuration in `CMakeLists.txt`
- [X] T003 [P] Add the Google Test dependency configuration in `cmake/GoogleTest.cmake`
- [X] T004 [P] Configure MISRA C++ 2023 static-analysis settings in `config/misra_cpp2023.json`
- [X] T005 [P] Configure AUTOSAR CP 4.4 build profile placeholders in `config/autosar_cp44.cmake`
- [X] T006 [P] Add the CANoe/Vector DBC test configuration in `config/canoe_hil.json`
- [X] T007 [P] Create the unit-test coverage configuration for 100% core branch coverage in `config/coverage.cmake`

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: Create all shared DTOs, ports, state definitions, and service adapters required before
user-story implementation.

**CRITICAL**: No user story work can begin until this phase is complete.

- [X] T008 [P] Create the operating-mode enum `Off`, `Auto`, `Manual`, `ECO`, `FaultDegraded` in `src/ac/OperatingMode.hpp`
- [X] T009 [P] Create the control-type and priority enums in `src/ac/ControlRequestTypes.hpp`
- [X] T010 [P] Create the fan-level validation DTO in `src/ac/FanLevel.hpp`
- [X] T011 [P] Create the temperature validation DTO in `src/ac/TargetTemperature.hpp`
- [X] T012 [P] Create the recirculation DTO in `src/ac/RecirculationMode.hpp`
- [X] T013 [P] Create the `ControlRequest` DTO with `sequence_id`, `priority`, `control_type`, `requested_value`, and `received_timestamp` in `src/ac/dto/ControlRequest.hpp`
- [X] T014 [P] Create the `ControlConfirmation` DTO with `sequence_id`, `control_type`, `confirmed_value`, `status`, and `fault_code` in `src/ac/dto/ControlConfirmation.hpp`
- [X] T015 [P] Create the `AirConditioningState` DTO with operating mode, target temperature, fan level, recirculation mode, availability flags, communication state, and active DTC set in `src/ac/dto/AirConditioningState.hpp`
- [X] T016 [P] Create the `DiagnosticState` DTO with DTC ID, fault source, active state, timestamp, and recovery confirmation in `src/ac/dto/DiagnosticState.hpp`
- [X] T017 [P] Create the `PreferenceBlock` DTO with target temperature, fan level, recirculation mode, and validity marker in `src/ac/dto/PreferenceBlock.hpp`
- [X] T018 [P] Create the `CompressorFeedback` DTO with feedback value, last-valid timestamp, 500 ms timeout, and validity in `src/ac/dto/CompressorFeedback.hpp`
- [X] T019 Implement the range validation for temperature 16-30閹虹煰 and fan 0-5 in `src/ac/ValueValidation.cpp` (depends on T010, T011)
- [X] T020 [P] Create the HMI asynchronous IPC request and notification types in `src/hmi/HmiIpcTypes.hpp` (depends on T013, T014, T015)
- [X] T021 [P] Create the RTE Application SWC port declarations in `src/autosar/ac_swc/RteAcPorts.hpp` (depends on T015)
- [X] T022 [P] Create the CAN normalized signal types for compressor feedback and BCM status in `src/autosar/can/CanSignalTypes.hpp` (depends on T018)
- [X] T023 [P] Create the NvM preference service interface in `src/autosar/nvm/NvmPreferenceService.hpp` (depends on T017)
- [X] T024 [P] Create the Dcm/DTC reporting service interface in `src/autosar/dcm/DtcService.hpp` (depends on T016)
- [X] T025 Implement the HMI asynchronous event queue skeleton in `src/hmi/HmiEventQueue.cpp` (depends on T020)
- [X] T026 Implement the statechart transition dispatcher entry point in `src/ac/Statechart.cpp` (depends on T008, T015)
- [X] T027 Implement the request-priority arbiter skeleton in `src/ac/RequestArbiter.cpp` (depends on T009, T013)

**Checkpoint**: Shared DTOs and service boundaries are ready; user-story implementation may start.

---

## Phase 3: User Story 1 - Temperature Adjustment (Priority: P1) 妫ｅ啫绠?MVP

**Goal**: Accept and confirm target temperatures only within 16-30閹虹煰 and expose request status.

**Independent Test**: Google Test verifies values 15, 16, 22, 30, and 31; HMI receives Pending,
Confirmed, or Rejected status only for valid transitions.

### Tests for User Story 1

- [X] T028 [P] [US1] Write failing boundary Google Tests for 16閹虹煰 and 30閹虹煰 in `tests/unit/ac/TemperatureControlTest.cpp`
- [X] T029 [P] [US1] Write failing out-of-range Google Tests for 15閹虹煰 and 31閹虹煰 in `tests/unit/ac/TemperatureControlTest.cpp`
- [X] T030 [P] [US1] Write failing concurrent-request priority Google Tests in `tests/unit/ac/RequestPriorityTest.cpp` (depends on T027)

### Implementation for User Story 1

- [X] T031 [US1] Implement temperature request validation in `src/ac/TemperatureControl.cpp` (depends on T011, T019, T028, T029)
- [X] T032 [US1] Implement target-temperature state update and confirmation in `src/ac/TemperatureControl.cpp` (depends on T031)
- [X] T033 [US1] Implement rejected-request reason mapping for OutOfRange in `src/ac/TemperatureControl.cpp` (depends on T014, T032)
- [X] T034 [US1] Implement temperature-over-fan priority arbitration in `src/ac/RequestArbiter.cpp` (depends on T027, T030)
- [X] T035 [US1] Add HMI temperature request publication in `src/hmi/HmiIpcAdapter.cpp` (depends on T020, T032)
- [X] T036 [US1] Add HMI temperature confirmation notification in `src/hmi/HmiIpcAdapter.cpp` (depends on T014, T035)
- [ ] T037 [US1] Run `TemperatureControlTest.cpp` and `RequestPriorityTest.cpp` through Google Test (depends on T034, T036)

**Checkpoint**: Temperature adjustment is independently functional and boundary-tested.

---

## Phase 4: User Story 2 - Fan-Level Adjustment (Priority: P1)

**Goal**: Support fan states Off and levels 1-5 with boundary clamping and confirmed HMI feedback.

**Independent Test**: Google Test verifies all states 0-5 and rejection of values outside that range.

### Tests for User Story 2

- [X] T038 [P] [US2] Write failing fan boundary Google Tests for 0 and 5 in `tests/unit/ac/FanControlTest.cpp`
- [X] T039 [P] [US2] Write failing fan invalid-range Google Tests for -1 and 6 in `tests/unit/ac/FanControlTest.cpp`

### Implementation for User Story 2

- [X] T040 [US2] Implement fan request validation in `src/ac/FanControl.cpp` (depends on T010, T019, T038, T039)
- [X] T041 [US2] Implement accepted fan state update and confirmation in `src/ac/FanControl.cpp` (depends on T040)
- [X] T042 [US2] Implement fan boundary clamping and rejected OutOfRange mapping in `src/ac/FanControl.cpp` (depends on T014, T041)
- [X] T043 [US2] Add HMI fan request publication in `src/hmi/HmiIpcAdapter.cpp` (depends on T020, T042)
- [X] T044 [US2] Add HMI fan status notification in `src/hmi/HmiIpcAdapter.cpp` (depends on T014, T043)
- [ ] T045 [US2] Run `FanControlTest.cpp` through Google Test (depends on T044)

**Checkpoint**: Fan adjustment is independently functional and range-tested.

---

## Phase 5: User Story 3 - Recirculation Switching (Priority: P1)

**Goal**: Switch between Interior and Exterior modes only when the actuator position is available
and confirmed.

**Independent Test**: Google Test covers Interior/Exterior transitions and unavailable-actuator
holding behavior.

### Tests for User Story 3

- [X] T046 [P] [US3] Write failing recirculation state-transition Google Tests in `tests/unit/ac/RecirculationControlTest.cpp`
- [X] T047 [P] [US3] Write failing unavailable-actuator Google Tests in `tests/unit/ac/RecirculationControlTest.cpp`

### Implementation for User Story 3

- [X] T048 [US3] Implement Interior/Exterior request validation in `src/ac/RecirculationControl.cpp` (depends on T012, T046)
- [X] T049 [US3] Implement confirmed recirculation position update in `src/ac/RecirculationControl.cpp` (depends on T048)
- [X] T050 [US3] Implement unavailable-actuator hold behavior in `src/ac/RecirculationControl.cpp` (depends on T047, T049)
- [X] T051 [US3] Add HMI recirculation request publication in `src/hmi/HmiIpcAdapter.cpp` (depends on T020, T050)
- [X] T052 [US3] Add HMI recirculation status notification in `src/hmi/HmiIpcAdapter.cpp` (depends on T014, T051)
- [X] T053 [US3] Add BCM recirculation normalized-signal adapter in `src/autosar/can/BcmRecirculationAdapter.cpp` (depends on T022, T050)
- [ ] T054 [US3] Run `RecirculationControlTest.cpp` through Google Test (depends on T052, T053)

**Checkpoint**: Recirculation switching is independently functional and fault-tested.

---

## Phase 6: User Story 4 - HMI Interaction Boundary (Priority: P2)

**Goal**: Clearly distinguish pending, confirmed, rejected, unavailable, and degraded HMI states
without blocking the UI.

**Independent Test**: Google Test and contract tests verify sequence correlation and
Pending/Confirmed/Rejected/Timeout notifications.

### Tests for User Story 4

- [X] T055 [P] [US4] Write failing HMI contract tests for all request-status values in `tests/unit/hmi/HmiIpcContractTest.cpp`
- [X] T056 [P] [US4] Write failing HMI stale-sequence and timeout tests in `tests/unit/hmi/HmiIpcContractTest.cpp`
- [X] T057 [P] [US4] Write failing HMI StateChanged availability tests in `tests/unit/hmi/HmiIpcContractTest.cpp`

### Implementation for User Story 4

- [X] T058 [US4] Implement asynchronous HMI request dispatch in `src/hmi/HmiIpcAdapter.cpp` (depends on T025, T055)
- [X] T059 [US4] Implement sequence-correlated RequestStatus emission in `src/hmi/HmiIpcAdapter.cpp` (depends on T014, T056)
- [X] T060 [US4] Implement StateChanged availability/status emission in `src/hmi/HmiIpcAdapter.cpp` (depends on T015, T057)
- [X] T061 [US4] Implement HMI stale-request timeout handling in `src/hmi/HmiIpcAdapter.cpp` (depends on T058, T059)
- [X] T062 [US4] Integrate RTE HMI service ports in `src/autosar/ac_swc/RteAcService.cpp` (depends on T021, T060)
- [ ] T063 [US4] Run HMI IPC Google Tests and contract validation (depends on T061, T062)

**Checkpoint**: HMI interactions are asynchronous, correlated, and independently testable.

---

## Phase 7: User Story 5 - Fault Degradation (Priority: P2)

**Goal**: Enter FaultDegraded after 500 ms compressor-feedback loss, close the compressor,
limit the fan to low level, and report DTC state.

**Independent Test**: Google Test covers timeout, active DTC, compressor-off/fan-low behavior,
independent actuator faults, recovery, and 100% statechart branches.

### Tests for User Story 5

- [X] T064 [P] [US5] Write failing 499 ms and 500 ms watchdog boundary Google Tests in `tests/unit/ac/CompressorWatchdogTest.cpp`
- [X] T065 [P] [US5] Write failing fault-state compressor-off/fan-low Google Tests in `tests/unit/ac/FaultDegradationTest.cpp`
- [X] T066 [P] [US5] Write failing DTC activation and recovery Google Tests in `tests/unit/ac/DtcStateTest.cpp`
- [X] T067 [P] [US5] Write failing independent fan/recirculation fault Google Tests in `tests/unit/ac/IndependentFaultTest.cpp`

### Implementation for User Story 5

- [X] T068 [US5] Implement the 500 ms compressor-feedback watchdog in `src/ac/CompressorWatchdog.cpp` (depends on T018, T064)
- [X] T069 [US5] Implement compressor-off/fan-low degradation transition in `src/ac/FaultDegradation.cpp` (depends on T008, T065, T068)
- [X] T070 [US5] Implement active DTC activation and recovery confirmation in `src/ac/DtcState.cpp` (depends on T016, T024, T066)
- [X] T071 [US5] Implement independent actuator availability transitions in `src/ac/IndependentFaultHandling.cpp` (depends on T015, T067)
- [X] T072 [US5] Implement CAN compressor feedback normalization in `src/autosar/can/CompressorFeedbackAdapter.cpp` (depends on T022, T068)
- [X] T073 [US5] Implement CAN compressor-command off routing in `src/autosar/can/CompressorCommandAdapter.cpp` (depends on T022, T069)
- [X] T074 [US5] Integrate DTC reporting through Dcm in `src/autosar/dcm/DtcReporter.cpp` (depends on T024, T070)
- [X] T075 [US5] Integrate degraded-state notification with HMI in `src/hmi/HmiIpcAdapter.cpp` (depends on T060, T069)
- [ ] T076 [US5] Run fault-degradation Google Tests and core 100% branch-coverage report (depends on T071, T074, T075)

**Checkpoint**: Fault degradation, DTC reporting, recovery, and independent faults are verified.

---

## Phase 8: Polish & Cross-Cutting Concerns

**Purpose**: Add persistence, HIL verification, static-analysis evidence, and documentation.

- [X] T077 [P] Implement NvM preference write and RAM-mirror update in `src/autosar/nvm/NvmPreferenceBlock.cpp` (depends on T017, T023)
- [X] T078 [P] Implement NvM startup restore and invalid-block safe default in `src/autosar/nvm/NvmPreferenceRestore.cpp` (depends on T077)
- [X] T079 [P] Add persisted temperature preference tests in `tests/unit/ac/NvmPreferenceTest.cpp` (depends on T077)
- [X] T080 [P] Add persisted fan preference tests in `tests/unit/ac/NvmPreferenceTest.cpp` (depends on T077)
- [X] T081 [P] Add persisted recirculation preference tests in `tests/unit/ac/NvmPreferenceTest.cpp` (depends on T077)
- [X] T082 Create CANoe compressor-loss HIL scenario in `tests/integration/canoe/CompressorLossScenario.cpp` (depends on T072, T073, T074)
- [X] T083 [P] Create CANoe HMI boundary HIL scenario in `tests/integration/canoe/HmiBoundaryScenario.cpp` (depends on T062)
- [X] T084 [P] Create CANoe independent-actuator-fault HIL scenario in `tests/integration/canoe/IndependentFaultScenario.cpp` (depends on T071)
- [X] T085 Configure 100% core statechart branch coverage gate in `config/coverage.cmake` (depends on T026, T076)
- [ ] T086 Run MISRA C++ 2023 analysis over `src/ac/` and `src/autosar/` (depends on T085)
- [ ] T087 Run the complete Google Test suite with the branch-coverage gate (depends on T037, T045, T054, T063, T076, T079, T080, T081)
- [ ] T088 Run the CANoe HIL scenarios and archive evidence (depends on T082, T083, T084)
- [X] T089 Update the runnable validation commands in `specs/001-ac-control-module/quickstart.md` (depends on T087, T088)
- [X] T090 Remove temporary/generated plan artifacts if any and verify only intended source/config/test files remain (depends on T089)

---

## Dependencies & Execution Order

### Phase Dependencies

- Phase 1 Setup: no dependencies.
- Phase 2 Foundational: depends on Phase 1; blocks all user-story work.
- Phase 3 US1: depends on Phase 2.
- Phase 4 US2: depends on Phase 2 and may run independently of US1.
- Phase 5 US3: depends on Phase 2 and may run independently of US1/US2.
- Phase 6 US4: depends on Phase 2 and shared HMI DTOs.
- Phase 7 US5: depends on Phase 2 and foundational statechart services.
- Phase 8 Polish: depends on all desired user stories.

### User Story Dependencies

- US1: independent after Phase 2.
- US2: independent after Phase 2.
- US3: independent after Phase 2; CAN adapter also uses foundational CAN types.
- US4: independent after Phase 2; integrates with all request DTOs.
- US5: independent after Phase 2; integrates with statechart and DTC services.

### Parallel Opportunities

- T002-T007 may execute in parallel.
- T008-T018 may execute in parallel.
- T028-T030 may execute in parallel inside US1 test setup.
- T038-T039 may execute in parallel inside US2 test setup.
- T046-T047 may execute in parallel inside US3 test setup.
- T055-T057 may execute in parallel inside US4 test setup.
- T064-T067 may execute in parallel inside US5 test setup.
- T077-T081 and T083-T084 may execute in parallel where file ownership differs.

---

## Parallel Example: User Story 1

```text
T028 Temperature boundary tests
T029 Temperature out-of-range tests
T030 Concurrent priority tests
T034 Temperature-over-fan arbitration
T035-T036 HMI temperature request/status adapters
```

---

## Implementation Strategy

### MVP First

1. Complete Phase 1 Setup.
2. Complete Phase 2 Foundational.
3. Complete Phase 3 US1 Temperature Adjustment.
4. Stop and run T037 Google Tests.
5. Use US1 as the MVP only after its independent test passes.

### Incremental Delivery

1. Add US2 fan control and run T045.
2. Add US3 recirculation and run T054.
3. Add US4 HMI boundary and run T063.
4. Add US5 fault degradation and run T076.
5. Complete persistence, HIL, MISRA, and coverage in Phase 8.
