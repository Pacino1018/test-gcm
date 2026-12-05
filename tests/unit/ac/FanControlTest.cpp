#include <gtest/gtest.h>
#include "ac/FanControl.hpp"
#include "ac/dto/AirConditioningState.hpp"

using namespace ac;

TEST(FanControlTest, AcceptsOffAndUpperBoundary) {
    AirConditioningState state;
    EXPECT_EQ(ConfirmationStatus::Confirmed,
              FanControl::set(state, 0, 1).status);
    EXPECT_EQ(ConfirmationStatus::Confirmed,
              FanControl::set(state, 5, 2).status);
    EXPECT_EQ(5, state.fan_level);
}

TEST(FanControlTest, RejectsOutOfRange) {
    AirConditioningState state;
    EXPECT_EQ(ConfirmationStatus::Rejected,
              FanControl::set(state, -1, 3).status);
    EXPECT_EQ(ConfirmationStatus::Rejected,
              FanControl::set(state, 6, 4).status);
    EXPECT_EQ(0, state.fan_level);
}
