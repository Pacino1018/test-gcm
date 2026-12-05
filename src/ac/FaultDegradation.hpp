#pragma once

#include "ac/dto/AirConditioningState.hpp"
#include "ac/Statechart.hpp"

namespace ac {
class FaultDegradation {
public:
    static void enter(Statechart& statechart) noexcept;
};
}
