#include "DtcService.hpp"
#include "ac/dto/DiagnosticState.hpp"

namespace ac {
void reportCompressorFeedbackDtc(DtcService& service,
                                 const DiagnosticState& state) noexcept {
    if (state.active) {
        service.setActive(state);
    } else {
        service.clear(state.dtc_id.c_str());
    }
}
}
