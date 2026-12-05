# Quickstart Validation

## Prerequisites

- C++17 toolchain configured for the target ECU build environment
- AUTOSAR CP 4.4 RTE configuration for the Application SWC
- Google Test configured for core unit tests
- CANoe with the Vector DBC and HIL test setup
- NvM block definitions for user preferences
- MISRA C++ 2023 analysis tooling

> Current environment note: CMake, a C++ compiler, GoogleTest tooling, MISRA analysis, and CANoe
> are not installed or not executable in this workspace. Repository validation therefore requires
> these tools to be installed in the target build environment before execution.

## Unit Validation

1. Run the state-machine Google Test suite.
2. Verify 100% branch coverage for Off, Auto, Manual, ECO, and FaultDegraded transitions.
3. Verify all temperature values at 15, 16, 22, 30, and 31 without accepting invalid targets.
4. Verify fan values at 0 and 5 and rejection of values outside 0-5.
5. Verify temperature priority when temperature and fan requests arrive concurrently.
6. Verify NvM startup restoration and invalid-block fallback.

**Expected evidence**: Google Test passes and core state-machine branch coverage report is 100%.

## CAN/HIL Validation

1. Start CANoe and transmit a valid compressor feedback signal.
2. Stop compressor feedback without changing any unrelated CAN signal.
3. Observe FaultDegraded mode after 500 ms: compressor off and fan limited to low level.
4. Verify the expected DTC becomes active and HMI receives a degraded-state notification.
5. Restore valid compressor feedback and confirm DTC recovery and mode re-entry behavior.
6. Inject fan actuator and recirculation actuator faults independently.
7. Confirm unrelated temperature, fan, or recirculation functions remain available as specified.

**Expected evidence**: CANoe logs show signal, timeout, DTC, and HMI state transitions matching
the contracts.

## Persistence Validation

1. Set temperature, fan, and recirculation preferences.
2. Accept NvM storage and remove power.
3. Restore power and verify only valid preferences are restored.
4. Corrupt or invalidate each preference block and verify safe startup behavior.

**Expected evidence**: No out-of-range values are restored and valid values survive power loss.
