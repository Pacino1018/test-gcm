#pragma once

#include "ac/ControlRequestTypes.hpp"
#include <cstdint>
#include <string>

namespace ac {
enum class ConfirmationStatus {
    Pending,
    Confirmed,
    Rejected,
    Timeout
};

struct ControlConfirmation {
    std::uint64_t sequence_id{0};
    ControlType control_type{ControlType::Recirculation};
    int confirmed_value{0};
    ConfirmationStatus status{ConfirmationStatus::Pending};
    std::string fault_code;
};
}
