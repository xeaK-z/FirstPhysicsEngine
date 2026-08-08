/*
 * Abstract class 
*/
#include <glm/glm.hpp>

class ForceGenerator{
    public:
        virtual glm::vec3 addForce(float mass) = 0;
};