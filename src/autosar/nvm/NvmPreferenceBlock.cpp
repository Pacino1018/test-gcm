#include "autosar/nvm/NvmPreferenceBlock.hpp"

namespace ac {
PreferenceBlock NvmPreferenceBlock::toBlock(
    const AirConditioningState& state) noexcept {
    PreferenceBlock block;
    block.target_temperature_c = state.target_temperature_c;
    block.fan_level = state.fan_level;
    block.recirculation_mode =
        state.recirculation_mode == RecirculationMode::Interior ? 0 : 1;
    block.validity_marker = true;
    return block;
}

bool NvmPreferenceBlock::writeFromState(
    NvmPreferenceService& nvm,
    const AirConditioningState& state) noexcept {
    return nvm.write(toBlock(state));
}
}
