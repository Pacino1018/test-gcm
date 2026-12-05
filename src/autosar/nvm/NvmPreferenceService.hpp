#pragma once

#include "ac/dto/PreferenceBlock.hpp"

namespace ac {
class NvmPreferenceService {
public:
    virtual ~NvmPreferenceService() = default;
    virtual bool read(PreferenceBlock& block) const noexcept = 0;
    virtual bool write(const PreferenceBlock& block) noexcept = 0;
};
}
