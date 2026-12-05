#pragma once

#include "ac/dto/AirConditioningState.hpp"
#include "ac/dto/ControlConfirmation.hpp"

namespace ac {
class FanControl {
public:
    static ControlConfirmation set(AirConditioningState& state, int value,
                                   std::uint64_t sequence) noexcept;
    static ControlConfirmation increment(AirConditioningState& state,
                                         std::uint64_t sequence) noexcept;
    static ControlConfirmation decrement(AirConditioningState& state,
                                         std::uint64_t sequence) noexcept;
};
}
