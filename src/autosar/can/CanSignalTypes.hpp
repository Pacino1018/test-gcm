#pragma once

#include <cstdint>

namespace ac {
enum class CompressorFeedbackValue {
    Off,
    On,
    Fault
};

struct NormalizedBcmStatus {
    bool recirculation_available{true};
    int recirculation_position{1};
};

struct NormalizedCompressorStatus {
    CompressorFeedbackValue feedback{CompressorFeedbackValue::Fault};
    std::uint64_t last_valid_timestamp{0};
};
}
