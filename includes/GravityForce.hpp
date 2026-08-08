#pragma once

#include "ForceGenerator.hpp"
#include "ForceAccumulator.hpp"
#include <glm/glm.hpp>

class GravityForce : public ForceGenerator{

    glm::vec3 GRAVITY = glm::vec3(0, -9.81f, 0);
    
    public:
        float mass;
        void addForce(ForceAccumulator* forceAccumulator) override;
};