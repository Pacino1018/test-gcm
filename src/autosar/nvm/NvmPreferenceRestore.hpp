#pragma once

#include "ac/dto/PreferenceBlock.hpp"
#include "autosar/nvm/NvmPreferenceService.hpp"

namespace ac {
bool restoreNvmPreferenceOrSafeDefault(
    NvmPreferenceService& nvm,
    PreferenceBlock& restored) noexcept;
}
