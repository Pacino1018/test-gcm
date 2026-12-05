#pragma once

#include "autosar/can/CanSignalTypes.hpp"
#include "ac/dto/CompressorFeedback.hpp"

namespace ac {
CompressorFeedback normalizeCompressorFeedback(
    CompressorFeedbackValue value,
    std::uint64_t timestamp) noexcept;
}
