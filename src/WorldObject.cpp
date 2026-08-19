#include "WorldObject.hpp"
#include <iostream>
#include <vector>
#include "RigidBody.hpp"

// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


WorldObject::WorldObject(RenderType renderType){ 
    transformMatrix = glm::translate(transformMatrix, position);
    this->renderType = renderType;
}

WorldObject::WorldObject(RenderType renderType, float *model){
    transformMatrix = glm::translate(transformMatrix, position);
    this->renderType = renderType;
}

void WorldObject::calculateTransformMatrix(glm::mat3 cubeRotationMatrix, glm::vec3 position){
    /*
        convert from object coordinates to world coordinates.
    */

    glm::mat4 rotation = glm::mat4(cubeRotationMatrix);
    glm::mat4 translation = glm::mat4(1.0f); 
    translation = glm::translate(translation, position);
    
    transformMatrix = translation * rotation;
}

void WorldObject::createRigidBody(){
    rigidBody.emplace();
}