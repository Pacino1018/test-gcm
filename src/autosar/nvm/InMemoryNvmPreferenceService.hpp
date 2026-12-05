#pragma once

#include "autosar/nvm/NvmPreferenceService.hpp"

namespace ac {
class InMemoryNvmPreferenceService final : public NvmPreferenceService {
public:
    bool read(PreferenceBlock& block) const noexcept override;
    bool write(const PreferenceBlock& block) noexcept override;

private:
    PreferenceBlock block_;
    bool has_value_{false};
};
}
