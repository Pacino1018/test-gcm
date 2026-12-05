#pragma once

#include "ac/OperatingMode.hpp"
#include "ac/dto/AirConditioningState.hpp"

namespace ac {
class Statechart {
public:
    explicit Statechart(AirConditioningState initial);

    bool enterOff() noexcept;
    bool enterAuto() noexcept;
    bool enterManual() noexcept;
    bool enterEco() noexcept;
    bool enterFaultDegraded() noexcept;
    bool confirmRecovery(OperatingMode recovery_mode) noexcept;
    OperatingMode mode() const noexcept;
    AirConditioningState& state() noexcept;

private:
    AirConditioningState state_;
};
}
