#include "../includes/ForceAccumulator.hpp"
#include "../includes/LinearAccumulator.hpp"
#include <gtest/gtest.h>

TEST(LinearAccumulatorClass, ObjectInitializedCorrectly){
    LinearAccumulator linearAccumulator;

    EXPECT_TRUE(linearAccumulator.forces.empty());
}

TEST(LinearAccumulatorClass, AddForceIntoAccumulatorTest){
    LinearAccumulator linearAccumulator;
    glm::vec3 exampleForce = glm::vec3(2,1,2);
    linearAccumulator.addForce(exampleForce);
    EXPECT_EQ(linearAccumulator.forces.size(), 1);
}