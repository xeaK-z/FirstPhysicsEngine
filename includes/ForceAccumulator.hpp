#pragma once

#include <vector>

// Math libraries
#include <glm/glm.hpp>

class ForceAccumulator{
    public:
        std::vector<glm::vec3> forces;
        
        ForceAccumulator();
};
