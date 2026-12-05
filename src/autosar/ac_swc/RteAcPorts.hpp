#pragma once

#include "ac/dto/AirConditioningState.hpp"
#include "ac/dto/ControlRequest.hpp"

namespace ac {
struct RteAcPorts {
    using RequestPort = void (*)(const ControlRequest&);
    using StatePort = void (*)(const AirConditioningState&);
};
}
