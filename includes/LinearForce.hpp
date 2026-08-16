#include "ForceGenerator.hpp"
#include "RigidBody.hpp"
#include "ForceAccumulator.hpp"
#include "TorqueAccumulator.hpp"
#include <glm/glm.hpp>

class LinearForce : public ForceGenerator{
    public:
        glm::vec3 force;

        void addForce(RigidBody* rigidBody) override;
        void addForceAtPoint(RigidBody* rigidBody, const glm::vec3 point);
};