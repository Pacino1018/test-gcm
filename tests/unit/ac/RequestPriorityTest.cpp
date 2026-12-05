#include <gtest/gtest.h>
#include "ac/RequestArbiter.hpp"

using namespace ac;

TEST(RequestPriorityTest, TemperatureOverridesFanWhenBothAreConcurrent) {
    ControlRequest temperature;
    temperature.control_type = ControlType::Temperature;
    temperature.priority = RequestPriority::Temperature;

    ControlRequest fan;
    fan.control_type = ControlType::Fan;
    fan.priority = RequestPriority::Fan;

    RequestArbiter arbiter;
    EXPECT_EQ(&temperature, arbiter.arbitrate(temperature, fan));
}
