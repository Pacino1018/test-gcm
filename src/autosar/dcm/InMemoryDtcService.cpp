#include "autosar/dcm/InMemoryDtcService.hpp"

namespace ac {
void InMemoryDtcService::setActive(
    const DiagnosticState& state) noexcept {
    if (state.active) {
        active_.insert(state.dtc_id);
    }
}

void InMemoryDtcService::clear(const char* dtc_id) noexcept {
    if (dtc_id != nullptr) {
        active_.erase(dtc_id);
    }
}

bool InMemoryDtcService::isActive(const char* dtc_id) const noexcept {
    return dtc_id != nullptr && active_.count(dtc_id) == 1;
}
}
