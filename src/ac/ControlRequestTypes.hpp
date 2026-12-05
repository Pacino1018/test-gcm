#pragma once

namespace ac {
enum class ControlType {
    Temperature,
    Fan,
    Recirculation
};

enum class RequestPriority {
    Temperature,
    Fan,
    Recirculation
};
}
