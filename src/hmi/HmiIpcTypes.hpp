#pragma once

#include "ac/dto/AirConditioningState.hpp"
#include "ac/dto/ControlConfirmation.hpp"
#include "ac/dto/ControlRequest.hpp"
#include <queue>

namespace ac {
using HmiRequestQueue = std::queue<ControlRequest>;

struct HmiStateChanged {
    AirConditioningState state;
};

struct HmiRequestStatus {
    ControlConfirmation confirmation;
};
}
