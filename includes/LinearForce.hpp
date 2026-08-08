#include "ForceGenerator.hpp"
#include "ForceAccumulator.hpp"
#include <glm/glm.hpp>

class LinearForce : public ForceGenerator{
    public:
        glm::vec3 force;

        void addForce(ForceAccumulator* forceAccumulator) override;
        void addForceAtPoint(ForceAccumulator *ForceAccumulator, const glm::vec3 point);
};