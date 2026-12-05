#pragma once

#include "hmi/HmiIpcTypes.hpp"
#include "ac/dto/AirConditioningState.hpp"
#include "ac/dto/ControlConfirmation.hpp"
#include "ac/dto/ControlRequest.hpp"

namespace ac {
class HmiIpcAdapter {
public:
    static bool isTimeout(const ControlConfirmation& confirmation,
                          std::uint64_t now,
                          std::uint64_t timeout_ms) noexcept;
    static HmiRequestStatus makeRequestStatus(
        const ControlConfirmation& confirmation) noexcept;
    static HmiStateChanged makeStateChanged(
        const AirConditioningState& state) noexcept;
};
}
