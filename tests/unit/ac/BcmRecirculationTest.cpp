#include <gtest/gtest.h>
#include "autosar/can/BcmRecirculationAdapter.hpp"
#include "ac/dto/AirConditioningState.hpp"

using namespace ac;

TEST(BcmRecirculationTest, HoldsConfirmedPositionWhenUnavailable) {
    AirConditioningState state;
    state.recirculation_mode = RecirculationMode::Exterior;
    NormalizedBcmStatus status;
    status.recirculation_available = false;
    status.recirculation_position = 1;

    EXPECT_FALSE(applyBcmRecirculationStatus(state, status));
    EXPECT_FALSE(state.recirculation_control_available);
    EXPECT_EQ(RecirculationMode::Exterior, state.recirculation_mode);
}

TEST(BcmRecirculationTest, UpdatesAvailablePosition) {
    AirConditioningState state;
    NormalizedBcmStatus status;
    status.recirculation_available = true;
    status.recirculation_position = 0;

    EXPECT_TRUE(applyBcmRecirculationStatus(state, status));
    EXPECT_EQ(RecirculationMode::Interior, state.recirculation_mode);
}
