#include <gtest/gtest.h>
#include "ac/RecirculationControl.hpp"
#include "ac/dto/AirConditioningState.hpp"

using namespace ac;

TEST(RecirculationControlTest, SwitchesBetweenModes) {
    AirConditioningState state;
    EXPECT_EQ(ConfirmationStatus::Confirmed,
              RecirculationControl::set(
                  state, RecirculationMode::Interior, 1).status);
    EXPECT_EQ(RecirculationMode::Interior, state.recirculation_mode);
}

TEST(RecirculationControlTest, HoldsPositionWhenUnavailable) {
    AirConditioningState state;
    state.recirculation_control_available = false;
    state.recirculation_mode = RecirculationMode::Exterior;

    auto result = RecirculationControl::set(
        state, RecirculationMode::Interior, 2);

    EXPECT_EQ(ConfirmationStatus::Rejected, result.status);
    EXPECT_EQ(RecirculationMode::Exterior, state.recirculation_mode);
}
