#pragma once

namespace ac {
struct PreferenceBlock {
    int target_temperature_c{22};
    int fan_level{0};
    int recirculation_mode{0};
    bool validity_marker{true};
};
}
