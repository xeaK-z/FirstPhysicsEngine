#include "GravityForce.hpp"


glm::vec3 GravityForce::addForce(float mass){
    glm::vec3 forceOfGravity = GRAVITY * mass;

    return forceOfGravity;
}