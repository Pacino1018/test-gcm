#include "ac/TemperatureControl.hpp"
#include "ac/ValueValidation.hpp"

namespace ac {
ControlConfirmation TemperatureControl::set(
    AirConditioningState& state,
    int value,
    std::uint64_t sequence) noexcept {
    ControlConfirmation confirmation;
    confirmation.sequence_id = sequence;
    confirmation.control_type = ControlType::Temperature;

    if (!state.temperature_control_available) {
        confirmation.status = ConfirmationStatus::Rejected;
        confirmation.fault_code = "TemperatureUnavailable";
        return confirmation;
    }
    if (!isValidTemperature(value)) {
        confirmation.status = ConfirmationStatus::Rejected;
        confirmation.confirmed_value = state.target_temperature_c;
        confirmation.fault_code = "OutOfRange";
        return confirmation;
    }

    state.target_temperature_c = value;
    confirmation.confirmed_value = value;
    confirmation.status = ConfirmationStatus::Confirmed;
    return confirmation;
}

ControlConfirmation TemperatureControl::increment(
    AirConditioningState& state,
    std::uint64_t sequence) noexcept {
    const int next = state.target_temperature_c >= 30
                         ? 30
                         : state.target_temperature_c + 1;
    return set(state, next, sequence);
}

ControlConfirmation TemperatureControl::decrement(
    AirConditioningState& state,
    std::uint64_t sequence) noexcept {
    const int next = state.target_temperature_c <= 16
                         ? 16
                         : state.target_temperature_c - 1;
    return set(state, next, sequence);
}

void TemperatureControl::markSensorFault(
    AirConditioningState& state) noexcept {
    state.temperature_control_available = false;
}

void TemperatureControl::confirmSensorRecovery(
    AirConditioningState& state) noexcept {
    state.temperature_control_available = true;
}
}
