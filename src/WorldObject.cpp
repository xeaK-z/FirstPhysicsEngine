#include "WorldObject.hpp"
#include <iostream>
#include <vector>

// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

WorldObject::WorldObject(){ 
    transformMatrix = glm::translate(transformMatrix, cubePosition);
}

void WorldObject::calculateTransformMatrix(glm::mat3 cubeRotationMatrix, glm::vec3 cubePosition){
    /*
        convert from object coordinates to world coordinates.
    */

    glm::mat4 rotation = glm::mat4(cubeRotationMatrix);
    glm::mat4 translation = glm::mat4(1.0f); 
    translation = glm::translate(translation, cubePosition);
    
    transformMatrix = translation * rotation;
}