#include "GravityForce.hpp"
#include "WorldObject.hpp"
#include "CollisionDetector.hpp"
#include "CollisionResolver.hpp"

class PhysicsEngine{
    public:
        CollisionDetector collisionDetector;
        CollisionResolver collisionResolver;

        void updateObject(WorldObject *cube, float deltaTime);
        void resolveCollisions(WorldObject line, WorldObject &cube);
        void resolveCollisions(WorldObject *line, WorldObject *cube);

    private:
        GravityForce gravityForce;
};