#pragma once

#include "ac/dto/AirConditioningState.hpp"
#include "autosar/can/CanSignalTypes.hpp"
#include "ac/RecirculationMode.hpp"

namespace ac {
bool applyBcmRecirculationStatus(
    AirConditioningState& state,
    const NormalizedBcmStatus& status) noexcept;
}
