#include "ac/FanControl.hpp"
#include "ac/ValueValidation.hpp"

namespace ac {
ControlConfirmation FanControl::set(
    AirConditioningState& state,
    int value,
    std::uint64_t sequence) noexcept {
    ControlConfirmation confirmation;
    confirmation.sequence_id = sequence;
    confirmation.control_type = ControlType::Fan;

    if (!state.fan_control_available) {
        confirmation.status = ConfirmationStatus::Rejected;
        confirmation.fault_code = "FanUnavailable";
        return confirmation;
    }
    if (!isValidFanLevel(value)) {
        confirmation.status = ConfirmationStatus::Rejected;
        confirmation.confirmed_value = state.fan_level;
        confirmation.fault_code = "OutOfRange";
        return confirmation;
    }

    state.fan_level = value;
    confirmation.confirmed_value = value;
    confirmation.status = ConfirmationStatus::Confirmed;
    return confirmation;
}

ControlConfirmation FanControl::increment(
    AirConditioningState& state,
    std::uint64_t sequence) noexcept {
    const int next = state.fan_level >= 5 ? 5 : state.fan_level + 1;
    return set(state, next, sequence);
}

ControlConfirmation FanControl::decrement(
    AirConditioningState& state,
    std::uint64_t sequence) noexcept {
    const int next = state.fan_level <= 0 ? 0 : state.fan_level - 1;
    return set(state, next, sequence);
}
}
