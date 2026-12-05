#include <gtest/gtest.h>
#include "ac/Statechart.hpp"
#include "ac/FaultDegradation.hpp"
#include "ac/dto/AirConditioningState.hpp"

using namespace ac;

TEST(FaultDegradationTest, EntersSafeModeWithCompressorOffStateAndLowFan) {
    AirConditioningState state;
    Statechart statechart(state);
    FaultDegradation::enter(statechart);

    EXPECT_EQ(OperatingMode::FaultDegraded, statechart.mode());
    EXPECT_EQ(1, statechart.state().fan_level);
}

TEST(FaultDegradationTest, RecoveryRequiresConfirmedValidState) {
    AirConditioningState state;
    Statechart statechart(state);
    FaultDegradation::enter(statechart);

    EXPECT_FALSE(statechart.confirmRecovery(OperatingMode::FaultDegraded));
    EXPECT_TRUE(statechart.confirmRecovery(OperatingMode::Manual));
    EXPECT_EQ(OperatingMode::Manual, statechart.mode());
}
