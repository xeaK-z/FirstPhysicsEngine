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


