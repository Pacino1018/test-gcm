#include "autosar/nvm/InMemoryNvmPreferenceService.hpp"
#include "ac/ValueValidation.hpp"

namespace ac {
bool InMemoryNvmPreferenceService::read(
    PreferenceBlock& block) const noexcept {
    if (!has_value_) {
        return false;
    }
    block = block_;
    return block.validity_marker &&
           isValidTemperature(block.target_temperature_c) &&
           isValidFanLevel(block.fan_level) &&
           block.recirculation_mode >= 0 &&
           block.recirculation_mode <= 1;
}

bool InMemoryNvmPreferenceService::write(
    const PreferenceBlock& block) noexcept {
    if (!block.validity_marker ||
        !isValidTemperature(block.target_temperature_c) ||
        !isValidFanLevel(block.fan_level) ||
        block.recirculation_mode < 0 ||
        block.recirculation_mode > 1) {
        return false;
    }
    block_ = block;
    has_value_ = true;
    return true;
}
}
