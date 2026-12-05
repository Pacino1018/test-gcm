#pragma once

#include <cstdint>
#include <string>

namespace ac {
enum class FaultSource {
    Sensor,
    Actuator,
    CAN,
    Internal
};

struct DiagnosticState {
    std::string dtc_id;
    FaultSource fault_source{FaultSource::Internal};
    bool active{false};
    std::uint64_t entered_timestamp{0};
    bool recovery_confirmed{false};
};
}
