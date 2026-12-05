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
}
