#include "autosar/can/BcmRecirculationAdapter.hpp"
#include "ac/dto/AirConditioningState.hpp"

namespace ac {
bool applyBcmRecirculationStatus(
    AirConditioningState& state,
    const NormalizedBcmStatus& status) noexcept {
    state.recirculation_control_available = status.recirculation_available;
    if (!status.recirculation_available) {
        return false;
    }
    state.recirculation_mode =
        status.recirculation_position == 0
            ? RecirculationMode::Interior
            : RecirculationMode::Exterior;
    return true;
}
}
