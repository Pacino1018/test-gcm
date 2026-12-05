#pragma once

#include "ac/RecirculationMode.hpp"
#include "ac/dto/AirConditioningState.hpp"
#include "ac/dto/ControlConfirmation.hpp"

namespace ac {
class RecirculationControl {
public:
    static ControlConfirmation set(AirConditioningState& state,
                                   RecirculationMode mode,
                                   std::uint64_t sequence) noexcept;
};
}
