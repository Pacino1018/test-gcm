#include "autosar/can/CanSignalTypes.hpp"
#include "ac/dto/CompressorFeedback.hpp"

namespace ac {
CompressorFeedback normalizeCompressorFeedback(
    CompressorFeedbackValue value,
    std::uint64_t timestamp) noexcept {
    CompressorFeedback feedback;
    feedback.feedback_value = static_cast<int>(value);
    feedback.last_valid_timestamp = timestamp;
    feedback.timeout_ms = 500;
    feedback.valid = value != CompressorFeedbackValue::Fault;
    return feedback;
}
}
