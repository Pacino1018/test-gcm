#include "autosar/can/CompressorCommandAdapter.hpp"

namespace ac {
CompressorCommand faultSafeCompressorCommand(
    bool compressor_feedback_valid) noexcept {
    return compressor_feedback_valid ? CompressorCommand::On
                                     : CompressorCommand::Off;
}
}
