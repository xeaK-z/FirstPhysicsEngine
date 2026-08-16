#include "LinearForce.hpp"

#include "RigidBody.hpp"
#include <glm/gtc/epsilon.hpp>
#include <gtest/gtest.h>


TEST(LinearForceClass, linearForceAddForceTest){
    LinearForce linearForceGenerator;
    RigidBody rigidBody;
    glm::vec3 force = glm::vec3(2,1,0);
    linearForceGenerator.force = glm::vec3(2,1,0);
    linearForceGenerator.addForce(&rigidBody);
    
    EXPECT_EQ(rigidBody.linearAccumulator.sumForces(), force);
}

TEST(LinearForceClass, linearForceAddForceAtPointTest){
    LinearForce linearForceGenerator;
    RigidBody rigidBody;
    glm::vec3 force = glm::vec3(2,1,0);
    glm::vec3 forceToApplyAt = glm::vec3(-0.3f, 0.5f, 0.0f);

    linearForceGenerator.force = glm::vec3(2,1,0);
    linearForceGenerator.addForceAtPoint(&rigidBody, forceToApplyAt);
    
    EXPECT_EQ(rigidBody.linearAccumulator.sumForces(), force);
    EXPECT_EQ(rigidBody.torqueAccumulator.sumForces(), glm::vec3(0.0f, 0.0f, -1.3f));
}
