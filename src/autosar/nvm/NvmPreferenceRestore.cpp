#include "autosar/nvm/NvmPreferenceRestore.hpp"

namespace ac {
bool restoreNvmPreferenceOrSafeDefault(
    NvmPreferenceService& nvm,
    PreferenceBlock& restored) noexcept {
    if (nvm.read(restored)) {
        return true;
    }

    restored.target_temperature_c = 22;
    restored.fan_level = 0;
    restored.recirculation_mode = 1;
    restored.validity_marker = true;
    return false;
}
}
