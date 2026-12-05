#include "ac/DtcState.hpp"

namespace ac {
DiagnosticState DtcState::compressorFeedbackLost(
    std::uint64_t timestamp) noexcept {
    DiagnosticState state;
    state.dtc_id = "C100_COMPR_FEEDBACK_LOST";
    state.fault_source = FaultSource::CAN;
    state.active = true;
    state.entered_timestamp = timestamp;
    state.recovery_confirmed = false;
    return state;
}

void DtcState::confirmRecovery(DiagnosticState& state) noexcept {
    state.active = false;
    state.recovery_confirmed = true;
}
}
