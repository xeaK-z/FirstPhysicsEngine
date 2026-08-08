#include "GravityForce.hpp"
#include <glm/gtc/epsilon.hpp>
#include <gtest/gtest.h>

TEST(GravityForceClass, OutputCorrectGravityForceOnObject){
    GravityForce gravityForceGenerator;
    float massOfObject = 5;
    
    glm::vec3 gravityForceOnObject = gravityForceGenerator.addForce(massOfObject);

    std::cout << "CHECK HERE, " << gravityForceOnObject.x << ", " << gravityForceOnObject.y << ", " << gravityForceOnObject.z << "\n";
    EXPECT_TRUE(glm::all(
    glm::epsilonEqual(
        gravityForceOnObject,
        glm::vec3(0, -49.05f, 0),
        0.0001f
    )
    ));
}