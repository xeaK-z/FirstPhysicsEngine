#include "GravityForce.hpp"
#include "ForceAccumulator.hpp"


void GravityForce::addForce(ForceAccumulator* ForceAccumulator){
    glm::vec3 forceOfGravity = GRAVITY * mass;

    ForceAccumulator->addForce(forceOfGravity);
}