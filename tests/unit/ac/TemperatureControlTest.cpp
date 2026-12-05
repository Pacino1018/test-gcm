#include <gtest/gtest.h>
#include "ac/TemperatureControl.hpp"
#include "ac/dto/AirConditioningState.hpp"

using namespace ac;

TEST(TemperatureControlTest, AcceptsLowerBoundary) {
    AirConditioningState state;
    auto confirmation = TemperatureControl::set(state, 16, 1);
    EXPECT_EQ(ConfirmationStatus::Confirmed, confirmation.status);
    EXPECT_EQ(16, state.target_temperature_c);
}

TEST(TemperatureControlTest, AcceptsUpperBoundary) {
    AirConditioningState state;
    auto confirmation = TemperatureControl::set(state, 30, 2);
    EXPECT_EQ(ConfirmationStatus::Confirmed, confirmation.status);
    EXPECT_EQ(30, state.target_temperature_c);
}

TEST(TemperatureControlTest, RejectsOutOfRange) {
    AirConditioningState state;
    auto low = TemperatureControl::set(state, 15, 3);
    auto high = TemperatureControl::set(state, 31, 4);
    EXPECT_EQ(ConfirmationStatus::Rejected, low.status);
    EXPECT_EQ(ConfirmationStatus::Rejected, high.status);
    EXPECT_EQ(22, state.target_temperature_c);
}
