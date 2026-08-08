#include "LinearForce.hpp"
#include "ForceAccumulator.hpp"
#include <glm/glm.hpp>

void LinearForce::addForce(ForceAccumulator* forceAccumulator){
    forceAccumulator->addForce(force);
}