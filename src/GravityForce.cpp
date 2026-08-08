#include "GravityForce.hpp"
#include "ForceAccumulator.hpp"


void GravityForce::addForce(ForceAccumulator* ForceAccumulator, float mass){
    glm::vec3 forceOfGravity = GRAVITY * mass;

    ForceAccumulator->addForce(forceOfGravity);
}