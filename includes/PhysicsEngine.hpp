#include "GravityForce.hpp"
#include "WorldObject.hpp"

class PhysicsEngine{
    public:
        void updateObject(WorldObject *cube, float deltaTime);

    private:
        GravityForce gravityForce;
};