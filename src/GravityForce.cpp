#include "GravityForce.hpp"
#include "ForceAccumulator.hpp"


void GravityForce::addForce(RigidBody* rigidBody){
    glm::vec3 forceOfGravity = GRAVITY * mass;

    rigidBody->linearAccumulator.addForce(forceOfGravity);
}