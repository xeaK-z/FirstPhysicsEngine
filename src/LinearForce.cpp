#include "LinearForce.hpp"
#include "ForceAccumulator.hpp"
#include "TorqueAccumulator.hpp"
#include "RigidBody.hpp"
#include <glm/glm.hpp>

float momentOfInertia = 0.0f;

void LinearForce::addForce(RigidBody* rigidBody){
    rigidBody->linearAccumulator.addForce(force);
}

void LinearForce::addForceAtPoint(RigidBody* rigidBody, const glm::vec3 point){
    /**
     * As usual we add the force the centre of mass experiences
     * But we must take into account the torque it could produce 
     * since it could be an off centre application of force.
     */
    rigidBody->linearAccumulator.addForce(force);
    glm::vec3 torque = glm::cross(point, force);
    rigidBody->torqueAccumulator.addForce(torque);
}