#pragma once

#include "LinearAccumulator.hpp"
#include "TorqueAccumulator.hpp"

class RigidBody{
    public: 
        float mass = 1.0f;
        float inverseMass = 1/mass;

        glm::vec3 velocity = glm::vec3(0,0,0);
        glm::vec3 acceleration = glm::vec3(0,0,0);

        LinearAccumulator linearAccumulator;
        TorqueAccumulator torqueAccumulator;

};