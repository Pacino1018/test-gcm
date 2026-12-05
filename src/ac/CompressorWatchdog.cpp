#include "ac/CompressorWatchdog.hpp"

namespace ac {
bool CompressorWatchdog::hasTimedOut(
    const CompressorFeedback& feedback,
    std::uint64_t now) noexcept {
    if (now < feedback.last_valid_timestamp) {
        return false;
    }
    return now - feedback.last_valid_timestamp > TimeoutMs;
}
}
