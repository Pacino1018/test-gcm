# CAN/DBC Signal Contract

## Transport

- CAN FD transport is routed through CanIf and PduR.
- Signal definitions are maintained in a Vector DBC file.
- The Application SWC receives normalized RTE values rather than raw CAN frames.

## Compressor Status Signals

### BCM_AC_CompressorFeedback

- `bus`: CAN FD
- `direction`: ECU receives from compressor controller
- `valid_states`: 0 = Off, 1 = On, 2 = Fault
- `timeout`: 500 ms
- `timeout_behavior`: enter FaultDegraded mode

### AC_CompressorCommand

- `bus`: CAN FD
- `direction`: ECU sends to compressor controller
- `states`: 0 = Off, 1 = On
- `fault_behavior`: off

### BCM_AirDistributionStatus

- `bus`: CAN FD
- `direction`: ECU receives from BCM
- `signals`: recirculation position and availability
- `fault_behavior`: hold the confirmed position and mark recirculation unavailable

## Routing Rules

- Raw signal scaling and endianness remain in DBC/Com configuration.
- PduR routes the mapped PDU to the appropriate AUTOSAR service or SWC receiver.
- Timeout counters are not reset by stale or invalid bus messages.
- No statechart transition relies on a raw CAN frame directly.

## Diagnostic Mapping

- Compressor feedback loss produces an active DTC and FaultDegraded operating mode.
- The DTC may be cleared only after valid compressor feedback and mode recovery are confirmed.
- Fault state and DTC state remain visible in HMI notifications.
