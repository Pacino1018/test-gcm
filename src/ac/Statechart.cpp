#include "ac/Statechart.hpp"

namespace ac {
Statechart::Statechart(AirConditioningState initial) : state_(initial) {}

bool Statechart::enterOff() noexcept {
    if (state_.operating_mode == OperatingMode::FaultDegraded) {
        return false;
    }
    state_.operating_mode = OperatingMode::Off;
    return true;
}

bool Statechart::enterAuto() noexcept {
    if (state_.operating_mode == OperatingMode::FaultDegraded) {
        return false;
    }
    state_.operating_mode = OperatingMode::Auto;
    return true;
}

bool Statechart::enterManual() noexcept {
    if (state_.operating_mode == OperatingMode::FaultDegraded) {
        return false;
    }
    state_.operating_mode = OperatingMode::Manual;
    return true;
}

bool Statechart::enterEco() noexcept {
    if (state_.operating_mode == OperatingMode::FaultDegraded) {
        return false;
    }
    state_.operating_mode = OperatingMode::ECO;
    return true;
}

bool Statechart::enterFaultDegraded() noexcept {
    state_.operating_mode = OperatingMode::FaultDegraded;
    state_.fan_level = 1;
    state_.active_dtcs.insert("C100_COMPR_FEEDBACK_LOST");
    return true;
}

bool Statechart::confirmRecovery(OperatingMode recovery_mode) noexcept {
    if (state_.operating_mode != OperatingMode::FaultDegraded) {
        return false;
    }
    if (recovery_mode == OperatingMode::FaultDegraded) {
        return false;
    }
    state_.operating_mode = recovery_mode;
    state_.active_dtcs.erase("C100_COMPR_FEEDBACK_LOST");
    return true;
}

OperatingMode Statechart::mode() const noexcept {
    return state_.operating_mode;
}

AirConditioningState& Statechart::state() noexcept {
    return state_;
}
}
