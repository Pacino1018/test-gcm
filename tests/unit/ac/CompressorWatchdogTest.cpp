#include <gtest/gtest.h>
#include "ac/CompressorWatchdog.hpp"
#include "ac/dto/CompressorFeedback.hpp"

using namespace ac;

TEST(CompressorWatchdogTest, DoesNotTimeoutAt499Or500Ms) {
    CompressorFeedback feedback;
    feedback.last_valid_timestamp = 1000;
    feedback.valid = true;
    EXPECT_FALSE(CompressorWatchdog::hasTimedOut(feedback, 1499));
    EXPECT_FALSE(CompressorWatchdog::hasTimedOut(feedback, 1500));
}

TEST(CompressorWatchdogTest, TimesOutAbove500Ms) {
    CompressorFeedback feedback;
    feedback.last_valid_timestamp = 1000;
    feedback.valid = true;
    EXPECT_TRUE(CompressorWatchdog::hasTimedOut(feedback, 1501));
}
