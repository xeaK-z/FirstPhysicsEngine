#include "../includes/ForceAccumulator.hpp"
#include <gtest/gtest.h>

TEST(ForceAccumulatorClass, ObjectInitializedCorrectly){
    ForceAccumulator forceAccumulator;

    EXPECT_TRUE(forceAccumulator.forces.empty());
}

TEST(ForceAccumulator, AddForceIntoAccumulatorTest){
    ForceAccumulator forceAccumulator;
    glm::vec3 exampleForce = glm::vec3(2,1,2);
    forceAccumulator.addForce(exampleForce);
    EXPECT_EQ(forceAccumulator.forces.size(), 1);
}

TEST(ForceAccumulator, ClearForcesInAccumulator){
    ForceAccumulator forceAccumulator;
    glm::vec3 exampleForce = glm::vec3(2,1,2);
    forceAccumulator.addForce(exampleForce);
    forceAccumulator.clearForces();
    EXPECT_EQ(forceAccumulator.forces.size(), 0);
}

TEST(ForceAccumulator, SumForcesInAccumulator){
    ForceAccumulator forceAccumulator;
    glm::vec3 exampleForce = glm::vec3(2,1,2);
    glm::vec3 exampleForce2 = glm::vec3(2,2,2);
    forceAccumulator.addForce(exampleForce);
    forceAccumulator.addForce(exampleForce2);
    EXPECT_EQ(forceAccumulator.sumForces(), glm::vec3(4,3,4));
}