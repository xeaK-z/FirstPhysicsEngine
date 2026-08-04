#include "../includes/ForceAccumulator.hpp"
#include <gtest/gtest.h>

TEST(ForceAccumulatorClass, ObjectInitializedCorrectly){
    ForceAccumulator forceAccumulator;

    EXPECT_TRUE(forceAccumulator.forces.empty());
}