#include "../includes/ForceAccumulator.hpp"

#include <iostream>
#include <vector>

// Math libraries
#include <glm/glm.hpp>


ForceAccumulator::ForceAccumulator(){
}

void ForceAccumulator::addForce(glm::vec3 Force){
    /* 
     * Copy object of force and place in back of the vector
     * Might use embrace_back in the future
    */
    forces.push_back(Force);
}

void ForceAccumulator::clearForces(){
    forces.clear();
}

glm::vec3 ForceAccumulator::sumForces(){
    glm::vec3 totalForce(0.0f);
    for(const auto& force : forces){
        totalForce += force;
    }

    return totalForce;
}


