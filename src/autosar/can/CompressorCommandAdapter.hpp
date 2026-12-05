#pragma once

#include "autosar/can/CanSignalTypes.hpp"

namespace ac {
enum class CompressorCommand {
    Off,
    On
};

CompressorCommand faultSafeCompressorCommand(bool compressor_feedback_valid) noexcept;
}
