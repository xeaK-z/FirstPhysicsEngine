#include "LinearForce.hpp"
#include "ForceAccumulator.hpp"
#include "TorqueAccumulator.hpp"
#include <glm/glm.hpp>

float momentOfInertia = 0.0f;

void LinearForce::addForce(ForceAccumulator* forceAccumulator){
    forceAccumulator->addForce(force);
}

void LinearForce::addForceAtPoint(ForceAccumulator* ForceAccumulator, TorqueAccumulator* TorqueAccumulator, const glm::vec3 point){
    /**
     * As usual we add the force the centre of mass experiences
     * But we must take into account the torque it could produce 
     * since it could be an off centre application of force.
     */
    ForceAccumulator->addForce(force);
    glm::vec3 torque = glm::cross(point, force);
    TorqueAccumulator->addForce(torque);
}