#pragma once

#include "ac/OperatingMode.hpp"
#include "ac/RecirculationMode.hpp"
#include <set>
#include <string>

namespace ac {
struct AirConditioningState {
    OperatingMode operating_mode{OperatingMode::Off};
    int target_temperature_c{22};
    int fan_level{0};
    RecirculationMode recirculation_mode{RecirculationMode::Exterior};
    bool temperature_control_available{true};
    bool fan_control_available{true};
    bool recirculation_control_available{true};
    bool communication_available{true};
    std::set<std::string> active_dtcs;
};
}
