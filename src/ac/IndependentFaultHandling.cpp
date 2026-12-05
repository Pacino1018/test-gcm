#include "ac/IndependentFaultHandling.hpp"

namespace ac {
void IndependentFaultHandling::markFanUnavailable(
    AirConditioningState& state) noexcept {
    state.fan_control_available = false;
}

void IndependentFaultHandling::markRecirculationUnavailable(
    AirConditioningState& state) noexcept {
    state.recirculation_control_available = false;
}
}
