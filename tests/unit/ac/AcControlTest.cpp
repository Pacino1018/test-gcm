#include <gtest/gtest.h>
#include "ac/RequestArbiter.hpp"
#include "ac/Statechart.hpp"
#include "ac/FaultDegradation.hpp"
#include "ac/IndependentFaultHandling.hpp"

using namespace ac;

TEST(RequestArbiterTest, TemperatureRequestWins) {
    ControlRequest temperature;
    temperature.control_type = ControlType::Temperature;
    temperature.priority = RequestPriority::Temperature;
    ControlRequest fan;
    fan.control_type = ControlType::Fan;
    fan.priority = RequestPriority::Fan;

    RequestArbiter arbiter;
    EXPECT_EQ(&temperature, arbiter.arbitrate(temperature, fan));
}

TEST(StatechartTest, FaultDegradationClosesCompressorStateAndLimitsFan) {
    AirConditioningState state;
    Statechart statechart(state);
    FaultDegradation::enter(statechart);

    EXPECT_EQ(OperatingMode::FaultDegraded, statechart.mode());
    EXPECT_EQ(1, statechart.state().fan_level);
    EXPECT_TRUE(statechart.state().active_dtcs.count(
        "C100_COMPR_FEEDBACK_LOST") == 1);
}

TEST(IndependentFaultTest, FaultsRemainIndependent) {
    AirConditioningState state;
    IndependentFaultHandling::markFanUnavailable(state);
    EXPECT_FALSE(state.fan_control_available);
    EXPECT_TRUE(state.temperature_control_available);
    EXPECT_TRUE(state.recirculation_control_available);
}

TEST(StatechartTest, FaultDegradationRequiresConfirmedRecovery) {
    AirConditioningState state;
    Statechart statechart(state);
    FaultDegradation::enter(statechart);
    EXPECT_FALSE(statechart.confirmRecovery(OperatingMode::FaultDegraded));
    EXPECT_TRUE(statechart.confirmRecovery(OperatingMode::Auto));
    EXPECT_EQ(OperatingMode::Auto, statechart.mode());
}
