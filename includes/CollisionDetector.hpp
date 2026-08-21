#pragma once

#include "WorldObject.hpp"
#include "Contact.hpp"

class CollisionDetector{
    public:
        bool checkCollisions(WorldObject *obj, WorldObject *obj2, Contact& contact);
        bool planeAndCube(WorldObject line, WorldObject cube, Contact& contact);
        
};

