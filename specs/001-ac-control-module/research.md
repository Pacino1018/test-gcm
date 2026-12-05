# Phase 0 Research

## Decision: C++17 within an AUTOSAR CP 4.4 Application SWC

- **Decision**: Implement the control logic as an Application SWC in C++17. Communication and
  hardware access are behind RTE and AUTOSAR services.
- **Rationale**: The constraint directly requires C++17 and AUTOSAR CP 4.4. This separation
  preserves deterministic control logic and testability while isolating CAN and hardware details.
- **Alternatives considered**: Direct hardware access from Application SWC was rejected because it
  violates AUTOSAR layering; C instead of C++17 was rejected because C++17 is mandatory.

## Decision: Independent statechart with five operating modes

- **Decision**: Model Off, Auto, Manual, ECO, and Fault Degraded as explicit statechart states.
  Business actions execute only after state-transition validation.
- **Rationale**: Separation makes every branch identifiable and enables 100% core state-machine
  branch coverage with Google Test.
- **Alternatives considered**: Boolean flags and nested conditionals were rejected because they
  obscure mutually exclusive states and make fault transitions harder to prove.

## Decision: Priority-arbitrated asynchronous requests

- **Decision**: HMI requests are queued as events. Temperature requests are assigned higher priority
  than fan requests; each request retains a sequence, requested value, and timeout outcome.
- **Rationale**: This prevents concurrent requests from overwriting independent control intent and
  preserves UI responsiveness without blocking.
- **Alternatives considered**: A shared mutable state was rejected due to race and stale-update risk;
  direct synchronous calls were rejected because they can block the UI thread.

## Decision: 500 ms compressor-feedback watchdog

- **Decision**: When compressor feedback is lost for more than 500 ms, enter Fault Degraded mode,
  command compressor off, allow fan at low level only, and report a DTC.
- **Rationale**: This implements the specified safety behavior without guessing less conservative
  thresholds.
- **Alternatives considered**: Retaining compressor operation was rejected because feedback loss
  cannot prove that the commanded state is safe.

## Decision: Independent degradation for affected actuators

- **Decision**: Sensor or actuator faults disable only the affected function. Fan loss disables
  fan control, recirculation actuator loss holds the confirmed position, and temperature loss
  limits or disables temperature control while independent functions remain available.
- **Rationale**: This meets the specification's fail-safe principle and avoids whole-system
  shutdown for a localized fault.
- **Alternatives considered**: Always shutting down the complete HVAC control was rejected because
  the specification permits unaffected functions to remain available.

## Decision: NvM preference persistence with runtime RAM mirror

- **Decision**: Maintain runtime copies for target temperature, fan preference, and recirculation
  preference. NvM writes occur for accepted preference changes; startup restores valid NvM blocks.
- **Rationale**: A RAM mirror provides bounded, deterministic control access while NvM supplies
  power-loss recovery.
- **Alternatives considered**: Reading NvM directly on each request was rejected due to latency and
  repeated nonvolatile access; invalid blocks are rejected at startup.

## Decision: Vector DBC/CAN FD signal boundary

- **Decision**: BCM and compressor interactions use CAN FD signals defined in Vector DBC.
  Com/CanIf/PduR are the communication boundary and the Application SWC receives normalized RTE
  values rather than raw frames.
- **Rationale**: This follows the stated architecture and keeps CAN payload/layout concerns outside
  the control statechart.
- **Alternatives considered**: Raw frame handling in Application SWC was rejected because it
  couples business logic to transport and defeats the AUTOSAR split.

## Decision: Verification evidence

- **Decision**: Google Test validates all state-machine branches and request-priority rules.
  CANoe HIL validates CAN FD reception/transmission, 500 ms timeout, actuator faults, and recovery.
- **Rationale**: Unit testing proves local logic; HIL proves integration behavior at the vehicle
  communication boundary.
- **Alternatives considered**: Unit-only verification was rejected because CAN timing and bus
  behavior cannot be proved locally; HIL-only verification was rejected because it is not efficient
  for branch-level coverage.
