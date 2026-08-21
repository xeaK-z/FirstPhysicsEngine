#include <iostream>
#include <filesystem>

#include "RenderType.hpp"

#include "CollisionDetector.hpp"
#include "Contact.hpp"
#include "WorldObject.hpp"


// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

bool CollisionDetector::checkCollisions(WorldObject *obj, WorldObject *obj2, Contact& contact){
    if(obj->renderType == RenderType::LINE && obj2->renderType == RenderType::CUBE){
        if(CollisionDetector::planeAndCube(*obj, *obj2, contact)){
            return true;
        };
        }
    
    return false;
}

bool CollisionDetector::planeAndCube(WorldObject line, WorldObject cube, Contact& contact){
    // collision line and cube 
    // n . p = d

    float plane_distance = line.position.y;
    glm::vec3 contactNormal = glm::vec3(0,1,0);
    int numOfVertices = std::size(cube.vertices) / 3;
    unsigned int z = 0;
    for(unsigned int i = 0; i < numOfVertices; i++){
        glm::vec4 worldPosOfVertex = cube.transformMatrix * glm::vec4(cube.vertices[z], cube.vertices[z+1], cube.vertices[z+2], 1.0f);
        float distanceOfVertexAndPlane = glm::dot(contactNormal, glm::vec3(worldPosOfVertex.x, worldPosOfVertex.y, worldPosOfVertex.z) - plane_distance);

        // if a vertex collides with the floor
        if(distanceOfVertexAndPlane < 0){
            glm::vec3 relativeContactPositionToObjectOrigin = worldPosOfVertex - (cube.transformMatrix * glm::vec4(0,0,0,1));
            contact.contactNormal = contactNormal;
            contact.relativeContactPositionToObjectOrigin = relativeContactPositionToObjectOrigin;
            /** data to return
             * 
             * contactNormal = glm::normalize(contactNormal)
             *  */ 
            return true;
        }
        z = z + 3;
    }
    return false;
}