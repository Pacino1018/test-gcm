#pragma once

#pragma once

#include "ac/dto/DiagnosticState.hpp"

namespace ac {
class DtcState {
public:
    static DiagnosticState compressorFeedbackLost(std::uint64_t timestamp) noexcept;
    static void confirmRecovery(DiagnosticState& state) noexcept;
};
}
