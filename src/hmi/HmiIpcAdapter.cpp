#include "hmi/HmiIpcAdapter.hpp"

namespace ac {
bool HmiIpcAdapter::isTimeout(const ControlConfirmation& confirmation,
                              std::uint64_t now,
                              std::uint64_t timeout_ms) noexcept {
    return confirmation.status == ConfirmationStatus::Pending &&
           now > timeout_ms;
}

HmiRequestStatus HmiIpcAdapter::makeRequestStatus(
    const ControlConfirmation& confirmation) noexcept {
    HmiRequestStatus status;
    status.confirmation = confirmation;
    return status;
}

HmiStateChanged HmiIpcAdapter::makeStateChanged(
    const AirConditioningState& state) noexcept {
    HmiStateChanged notification;
    notification.state = state;
    return notification;
}
}
