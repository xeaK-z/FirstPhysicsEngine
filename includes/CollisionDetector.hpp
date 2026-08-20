#pragma once

#include "WorldObject.hpp"
#include "Contact.hpp"

class CollisionDetector{
    public:
        bool planeAndCube(WorldObject line, WorldObject cube, Contact& contact);
        
};

