#include "PhysicsEngine.hpp"
#include "WorldObject.hpp"
#include "GravityForce.hpp"
#include "RenderType.hpp"

// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void PhysicsEngine::updateObject(WorldObject *cube, float deltaTime){
        if(!cube->rigidBody)return;
        gravityForce.mass = cube->rigidBody->mass;
        gravityForce.addForce(&cube->rigidBody.value());
        glm::vec3 accumulatedForce = cube->rigidBody->linearAccumulator.sumForces();

        cube->rigidBody->acceleration = accumulatedForce * cube->rigidBody->inverseMass;
        cube->position = cube->position + cube->rigidBody->velocity * deltaTime;
        cube->rigidBody->velocity = cube->rigidBody->velocity + cube->rigidBody->acceleration * deltaTime;
        
        glm::vec3 accumulatedTorqueForce = cube->rigidBody->torqueAccumulator.sumForces();
        
        cube->rigidBody->angularAcceleration = (cube->rigidBody->inverseTensor *  accumulatedTorqueForce);
        cube->rigidBody->angularVelocity = cube->rigidBody->angularVelocity+ (cube->rigidBody->angularAcceleration * deltaTime);

        glm::vec3 col1 = cube->rotationMatrix[0];
        glm::vec3 col2 = cube->rotationMatrix[1];
        glm::vec3 col3 = cube->rotationMatrix[2];

        
        glm::vec3 new_col1 = glm::cross(cube->rigidBody->angularVelocity, col1);
        glm::vec3 new_col2 = glm::cross(cube->rigidBody->angularVelocity, col2);
        glm::vec3 new_col3 = glm::cross(cube->rigidBody->angularVelocity, col3);

        glm::mat3 derivativeRotationMatrix = glm::mat3(new_col1, new_col2, new_col3);
        
        cube->rotationMatrix += derivativeRotationMatrix * deltaTime;

         /*
            Normalize the new vectors as because the angular Velocity gets bigger, 
            the resulting cross product vector get larger thus losing its
            orthonormal properties which can break the cube.

            A good solution is to switch to quarternions to represent orientation 
            instead.
        */
        cube->rotationMatrix[0] = glm::normalize(cube->rotationMatrix[0]);
        cube->rotationMatrix[1] = glm::normalize(cube->rotationMatrix[1]);
        cube->rotationMatrix[2] = glm::normalize(cube->rotationMatrix[2]);

        /* tell object to update transform Matrix*/
        cube->calculateTransformMatrix();

        cube->rigidBody->linearAccumulator.clearForces();
        
        cube->rigidBody->torqueAccumulator.clearForces();
}

 void PhysicsEngine::resolveCollisions(WorldObject line, WorldObject &cube){
 void PhysicsEngine::resolveCollisions(WorldObject *line, WorldObject *cube){
        if(!cube->rigidBody)return;
        Contact contact;
     
        if(line->renderType != RenderType::LINE)return;
        if(collisionDetector.checkCollisions(line, cube, contact)){
            contact.calculateBasisMatrix();
            collisionResolver.resolve(contact, cube);
        }

        /*
        
        if(collisionDetector.planeAndCube(*line, *cube, contact)){
            contact.calculateBasisMatrix();
            collisionResolver.resolve(contact, cube);
        }
            */
 }