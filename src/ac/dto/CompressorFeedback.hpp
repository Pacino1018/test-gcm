#pragma once

#include <cstdint>

namespace ac {
struct CompressorFeedback {
    int feedback_value{0};
    std::uint64_t last_valid_timestamp{0};
    std::uint64_t timeout_ms{500};
    bool valid{false};
};
}
