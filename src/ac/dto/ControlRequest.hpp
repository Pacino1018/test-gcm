#pragma once

#include "ac/ControlRequestTypes.hpp"
#include <cstdint>

namespace ac {
struct ControlRequest {
    std::uint64_t sequence_id{0};
    RequestPriority priority{RequestPriority::Recirculation};
    ControlType control_type{ControlType::Recirculation};
    int requested_value{0};
    std::uint64_t received_timestamp{0};
};
}
