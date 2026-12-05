#include "hmi/HmiIpcAdapter.hpp"

namespace ac {
bool HmiIpcAdapter::isTimeout(const ControlConfirmation& confirmation,
                              std::uint64_t now,
                              std::uint64_t timeout_ms) noexcept {
    return confirmation.status == ConfirmationStatus::Pending &&
           now > timeout_ms;
}
}
