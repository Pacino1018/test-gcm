#pragma once

#include "ac/dto/CompressorFeedback.hpp"
#include <cstdint>

namespace ac {
class CompressorWatchdog {
public:
    static constexpr std::uint64_t TimeoutMs = 500;
    static bool hasTimedOut(const CompressorFeedback& feedback,
                            std::uint64_t now) noexcept;
};
}
