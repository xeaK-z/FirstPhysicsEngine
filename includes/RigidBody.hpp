#pragma once

#include "LinearAccumulator.hpp"
#include "TorqueAccumulator.hpp"

/** This class contains all the information regarding physics.
 *  A rigid body attached to a world object is eligible for 
 *  undergoing physics calculations within the world.
 */

class RigidBody{
    public: 
        float mass = 1.0f;
        float inverseMass = 1/mass;

        float inertiaTensor = (1.0f/6.0f) * mass * 1; // in terms of body space
        float inverseTensor = 1/inertiaTensor;

        glm::vec3 angularVelocity = glm::vec3(0,0,0);
        glm::vec3 angularAcceleration = glm::vec3(0,0,0);

        glm::vec3 velocity = glm::vec3(0,0,0);
        glm::vec3 acceleration = glm::vec3(0,0,0);

        LinearAccumulator linearAccumulator;
        TorqueAccumulator torqueAccumulator;

};