#include "ac/RecirculationControl.hpp"

namespace ac {
ControlConfirmation RecirculationControl::set(
    AirConditioningState& state,
    RecirculationMode mode,
    std::uint64_t sequence) noexcept {
    ControlConfirmation confirmation;
    confirmation.sequence_id = sequence;
    confirmation.control_type = ControlType::Recirculation;

    if (!state.recirculation_control_available) {
        confirmation.status = ConfirmationStatus::Rejected;
        confirmation.confirmed_value =
            static_cast<int>(state.recirculation_mode);
        confirmation.fault_code = "Unavailable";
        return confirmation;
    }

    state.recirculation_mode = mode;
    confirmation.confirmed_value = static_cast<int>(mode);
    confirmation.status = ConfirmationStatus::Confirmed;
    return confirmation;
}
}
