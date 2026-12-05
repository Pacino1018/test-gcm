# Implementation Plan: Vehicle Air Conditioning Control Module

**Branch**: `001-ac-control-module` | **Date**: 2026-12-05 | **Spec**:
[spec.md](./spec.md)

**Input**: Feature specification from `/specs/001-ac-control-module/spec.md`

## Summary

Implement an ASIL-B-oriented vehicle air conditioning control module using C++17 on an
AUTOSAR Classic Platform 4.4 architecture. The Application SWC owns the statechart and
priority-arbitrated HMI requests. RTE exposes typed ports, while communication and hardware
boundaries are isolated behind AUTOSAR CanIf/PduR and MCAL/IoHwAb services.

The design covers 16-30°C temperature setting, fan levels 0-5, interior/exterior recirculation,
asynchronous HMI IPC, 500 ms compressor-feedback loss degradation, NvM preference persistence,
MISRA C++ 2023 rules, DTC reporting, Google Test branch coverage, and CANoe HIL verification.

## Technical Context

**Language/Version**: C++17 with MISRA C++ 2023 compliance evidence

**Primary Dependencies**: AUTOSAR CP 4.4, RTE, Com, CanIf, PduR, NvM, Dcm, MCAL, IoHwAb,
Vector DBC/CAN FD tooling

**Storage**: NvM blocks for temperature preference, fan preference, and recirculation preference;
RAM mirror for runtime state

**Testing**: Google Test for unit and state-machine branch coverage; CANoe HIL for CAN signals,
timeouts, and fault injection

**Target Platform**: ASIL-B automotive ECU with AUTOSAR CP 4.4 and CAN FD

**Project Type**: Embedded automotive Application SWC

**Performance Goals**: HMI state refresh at or below one application run-cycle; compressor
feedback timeout detected within 500 ms; UI requests never block the HMI thread

**Constraints**: Temperature 16-30°C; fan 0-5; temperature requests override fan requests;
temperature sensor/actuator failures and CAN feedback loss require defined degradation;
deterministic and bounded behavior is mandatory

**Scale/Scope**: One control SWC, RTE port contract, CAN/HMI/NvM/DTC integrations,
state-machine unit tests, and HIL scenarios

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

- Test-first delivery: PASS, with Google Test and CANoe scenarios planned before implementation.
- Small, complete changes: PASS, scoped to the single vehicle AC control feature.
- Stable interfaces: PASS, RTE, IPC, DBC, and DTC boundaries will be versioned and documented.
- Verification evidence: PASS, unit branch coverage and HIL evidence are explicit acceptance gates.
- Security/data protection: PASS, no credentials or personal data are stored; NvM data is limited
  to user preferences.
- MISRA and ASIL-B constraints: PASS for planning, with static analysis and safety evidence required
  before implementation completion.

Post-design gate: PASS if research, data model, contracts, and quickstart contain no unresolved
requirements or safety omissions.

## Project Structure

### Documentation (this feature)

```text
specs/001-ac-control-module/
├── plan.md
├── research.md
├── data-model.md
├── quickstart.md
├── contracts/
│   ├── hmi-ipc.md
│   └── dbc-signals.md
└── tasks.md
```

### Source Code (repository root)

```text
# Implementation source layout will be defined in /speckit-tasks.
# This plan creates no application source or test directories.
```

**Structure Decision**: The implementation source structure is deferred to `/speckit-tasks`
and `/speckit-implement`. The logical AUTOSAR structure is Application SWC -> RTE ->
CanIf/PduR/Com/NvM/Dcm and MCAL/IoHwAb. HMI IPC remains external to the Application SWC.

## Complexity Tracking

| Violation | Why Needed | Simpler Alternative Rejected Because |
|-----------|------------|-------------------------------------|
| None | No constitution violations were identified | Not applicable |
