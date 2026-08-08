#include "LinearForce.hpp"
#include "ForceAccumulator.hpp"
#include <glm/glm.hpp>

void LinearForce::addForce(ForceAccumulator* forceAccumulator){
    forceAccumulator->addForce(force);
}

void LinearForce::addForceAtPoint(ForceAccumulator* ForceAccumulator, const glm::vec3 point){
    /**
     * As usual we add the force the centre of mass experiences
     * But we must take into account the torque it could produce 
     * since it could be an off centre application of force.
     */
    ForceAccumulator->addForce(force);
}