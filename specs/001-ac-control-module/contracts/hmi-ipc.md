# HMI IPC Contract

## Model

HMI and the control module exchange asynchronous events. The HMI sends requests and receives
state/status notifications; neither side waits synchronously for the other.

## Requests

### SetTemperature

- `sequence_id`: monotonically ordered integer
- `target_temperature_c`: integer
- Valid range: 16-30
- HMI behavior: reject UI values outside the range and provide no successful status

### SetFanLevel

- `sequence_id`: monotonically ordered integer
- `fan_level`: integer
- Valid range: 0-5

### SetRecirculation

- `sequence_id`: monotonically ordered integer
- `mode`: Interior or Exterior

## Notifications

### StateChanged

- `operating_mode`: Off, Auto, Manual, ECO, or FaultDegraded
- `target_temperature_c`
- `fan_level`
- `recirculation_mode`
- `temperature_control_available`
- `fan_control_available`
- `recirculation_control_available`
- `communication_available`

### RequestStatus

- `sequence_id`
- `status`: Pending, Confirmed, Rejected, or Timeout
- `reason`: optional OutOfRange, Fault, Unavailable, or Stale

## Interaction Boundary

- HMI may request values but may not directly change actuator or diagnostic state.
- Pending requests are not reported as completed.
- Temperature requests take precedence over fan requests when concurrent.
- State notifications are sent after the control state is accepted or confirmed.
