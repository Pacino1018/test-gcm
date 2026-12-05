#include <gtest/gtest.h>
#include "autosar/nvm/InMemoryNvmPreferenceService.hpp"

using namespace ac;

TEST(NvmPreferenceTest, StoresAndRestoresValidPreferences) {
    InMemoryNvmPreferenceService nvm;
    PreferenceBlock block;
    block.target_temperature_c = 24;
    block.fan_level = 3;
    block.recirculation_mode = 1;
    EXPECT_TRUE(nvm.write(block));

    PreferenceBlock restored;
    EXPECT_TRUE(nvm.read(restored));
    EXPECT_EQ(24, restored.target_temperature_c);
    EXPECT_EQ(3, restored.fan_level);
    EXPECT_EQ(1, restored.recirculation_mode);
}

TEST(NvmPreferenceTest, RejectsOutOfRangePreferences) {
    InMemoryNvmPreferenceService nvm;
    PreferenceBlock block;
    block.target_temperature_c = 31;
    EXPECT_FALSE(nvm.write(block));
}
