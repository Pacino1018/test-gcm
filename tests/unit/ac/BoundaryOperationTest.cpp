#include <gtest/gtest.h>
#include "ac/TemperatureControl.hpp"
#include "ac/FanControl.hpp"

using namespace ac;

TEST(BoundaryOperationTest, TemperatureIncrementAndDecrementClamp) {
    AirConditioningState state;
    state.target_temperature_c = 30;
    TemperatureControl::increment(state, 1);
    EXPECT_EQ(30, state.target_temperature_c);

    state.target_temperature_c = 16;
    TemperatureControl::decrement(state, 2);
    EXPECT_EQ(16, state.target_temperature_c);
}

TEST(BoundaryOperationTest, FanIncrementAndDecrementClamp) {
    AirConditioningState state;
    state.fan_level = 5;
    FanControl::increment(state, 3);
    EXPECT_EQ(5, state.fan_level);

    state.fan_level = 0;
    FanControl::decrement(state, 4);
    EXPECT_EQ(0, state.fan_level);
}
