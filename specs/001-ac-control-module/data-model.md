# Data Model

## AirConditioningState

- **Fields**:
  - `operating_mode`: Off, Auto, Manual, ECO, or FaultDegraded
  - `target_temperature_c`: integer from 16 through 30
  - `fan_level`: integer from 0 through 5
  - `recirculation_mode`: Interior or Exterior
  - `temperature_control_available`: Boolean
  - `fan_control_available`: Boolean
  - `recirculation_control_available`: Boolean
  - `communication_available`: Boolean
  - `active_dtc`: set of active diagnostic codes
- **Validation**: Reject temperature outside 16-30°C and fan outside 0-5. Requests for unavailable
  controls do not change confirmed state.

## ControlRequest

- `sequence_id`: monotonically ordered identifier
- `priority`: Temperature, Fan, or Recirculation
- `control_type`: Temperature, Fan, or Recirculation
- `requested_value`: control-specific value
- `received_timestamp`: bounded local timing value

Temperature requests take priority over fan requests. Stale or timed-out requests cannot overwrite
a newer confirmed state.

State transitions: Queued -> Arbitration -> Accepted or Rejected -> PendingConfirmation or
Confirmed -> Timeout or Confirmed.

## ControlConfirmation

- `sequence_id`
- `control_type`
- `confirmed_value`
- `status`: Confirmed, Pending, Rejected, or Timeout
- `fault_code`: optional DTC identifier

## CompressorFeedback

- `feedback_value`
- `last_valid_timestamp`
- `timeout_ms`: fixed at 500
- `valid`: Boolean

Valid feedback produces no degradation. Feedback older than 500 ms enters FaultDegraded:
compressor off and fan limited to level 1.

## PreferenceBlock

- `target_temperature_c`
- `fan_level`
- `recirculation_mode`
- `validity_marker`

NvM content is accepted only when every field passes range and validity checks. Invalid or absent
content restores a documented safe startup default.

## DiagnosticState

- `dtc_id`
- `fault_source`: Sensor, Actuator, CAN, or Internal
- `active`: Boolean
- `entered_timestamp`
- `recovery_confirmed`: Boolean

Compressor feedback loss activates the specified DTC. Recovery requires valid feedback and confirmed
return to the prior or selected operating mode.
