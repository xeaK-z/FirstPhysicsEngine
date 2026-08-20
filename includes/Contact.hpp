#pragma once

// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Contact{
    public:
        glm::vec3 contactNormal;
        glm::vec3 relativeContactPositionToObjectOrigin;
        float restitution = 0.6f;
        glm::mat3 basisMatrix;
        glm::mat3 inverseBasisMatrix;
        void calculateBasisMatrix();
};
