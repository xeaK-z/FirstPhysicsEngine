#pragma once

#include <vector>
#include <optional>

#include "RigidBody.hpp"
#include "RenderType.hpp"

// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

/** This class is responsible for containing the position/orientation
 *  information for rendering into the world. It does not contain 
 *  any information regarding physics. 
 * 
 */

class WorldObject{
    public:
        /* Represents position in the world. This is the default position to spawn
           an object in.
        */
        glm::vec3 position = glm::vec3(0, 1.5, 0);
        glm::mat3 rotationMatrix = glm::mat3(1.0f); 

        float model[20];

        float vertices[12] = {
        -0.5f, 0.5f, 0.0f, // top left corner
        -0.5f, -0.5f, 0.0f, // bottom left corner
        0.5f, 0.5f, 0.0f, // top right corner
        0.5f, -0.5f, 0.0f // bottom right corner
          };
        
        RenderType renderType;
        std::optional<RigidBody> rigidBody;
      
          /* Convert from object coordinate space to world coordinate space*/
        glm::mat4 transformMatrix  = glm::mat4(1.0f);
        
        void calculateTransformMatrix(glm::mat3 cubeRotationMatrix, glm::vec3 cubePosition);
        WorldObject(RenderType renderType);
        WorldObject(RenderType renderType, float *model);
        void createRigidBody();
};