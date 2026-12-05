#pragma once

#include "ac/dto/PreferenceBlock.hpp"
#include "ac/dto/AirConditioningState.hpp"
#include "autosar/nvm/NvmPreferenceService.hpp"

namespace ac {
class NvmPreferenceBlock {
public:
    static PreferenceBlock toBlock(const AirConditioningState& state) noexcept;
    static bool writeFromState(NvmPreferenceService& nvm,
                               const AirConditioningState& state) noexcept;
};
}
