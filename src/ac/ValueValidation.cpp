#include "ac/ValueValidation.hpp"

namespace ac {
bool isValidTemperature(int value) noexcept {
    return value >= 16 && value <= 30;
}

bool isValidFanLevel(int value) noexcept {
    return value >= 0 && value <= 5;
}
}
