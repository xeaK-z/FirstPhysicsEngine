#include "ForceGenerator.hpp"
#include <glm/glm.hpp>

class GravityForce : public ForceGenerator{

    glm::vec3 GRAVITY = glm::vec3(0, -9.81f, 0);

    public:
        glm::vec3 addForce(float mass) override;
};