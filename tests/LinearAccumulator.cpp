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

TEST(LinearAccumulatorClass, ClearForcesInAccumulator){
    LinearAccumulator forceAccumulator;
    glm::vec3 exampleForce = glm::vec3(2,1,2);
    forceAccumulator.addForce(exampleForce);
    forceAccumulator.clearForces();
    EXPECT_EQ(forceAccumulator.forces.size(), 0);
}

TEST(LinearAccumulatorClass, SumForcesInAccumulator){
    LinearAccumulator forceAccumulator;
    glm::vec3 exampleForce = glm::vec3(2,1,2);
    glm::vec3 exampleForce2 = glm::vec3(2,2,2);
    forceAccumulator.addForce(exampleForce);
    forceAccumulator.addForce(exampleForce2);
    EXPECT_EQ(forceAccumulator.sumForces(), glm::vec3(4,3,4));
}