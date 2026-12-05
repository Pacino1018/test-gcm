#include <gtest/gtest.h>
#include "ac/IndependentFaultHandling.hpp"
#include "ac/dto/AirConditioningState.hpp"

using namespace ac;

TEST(IndependentFaultTest, FanFaultDoesNotDisableTemperature) {
    AirConditioningState state;
    IndependentFaultHandling::markFanUnavailable(state);

    EXPECT_FALSE(state.fan_control_available);
    EXPECT_TRUE(state.temperature_control_available);
    EXPECT_TRUE(state.recirculation_control_available);
}

TEST(IndependentFaultTest, RecirculationFaultDoesNotDisableTemperatureOrFan) {
    AirConditioningState state;
    IndependentFaultHandling::markRecirculationUnavailable(state);

    EXPECT_FALSE(state.recirculation_control_available);
    EXPECT_TRUE(state.temperature_control_available);
    EXPECT_TRUE(state.fan_control_available);
}
