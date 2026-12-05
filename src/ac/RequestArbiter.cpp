#include "ac/RequestArbiter.hpp"

namespace ac {
const ControlRequest* RequestArbiter::arbitrate(
    const ControlRequest& temperature,
    const ControlRequest& fan) noexcept {
    if (temperature.control_type == ControlType::Temperature) {
        return &temperature;
    }
    if (fan.control_type == ControlType::Fan) {
        return &fan;
    }
    return nullptr;
}
}
