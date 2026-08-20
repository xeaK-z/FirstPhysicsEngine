#pragma once

#include "Contact.hpp"
#include "WorldObject.hpp"

class CollisionResolver{
    public:
        void resolve(Contact contact, WorldObject *object);


};