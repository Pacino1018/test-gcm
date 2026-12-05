#pragma once

#include "ac/dto/AirConditioningState.hpp"

namespace ac {
class IndependentFaultHandling {
public:
    static void markFanUnavailable(AirConditioningState& state) noexcept;
    static void markRecirculationUnavailable(AirConditioningState& state) noexcept;
};
}
