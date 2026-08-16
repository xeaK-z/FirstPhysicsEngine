#pragma once

/*
 * Abstract class 
*/
#include <glm/glm.hpp>
#include "RigidBody.hpp"

class ForceGenerator{
    public:

    /*
     * Passing in pointer for forceaccumulator is a temporary soution.
     * This is to avoid coding in a rigid body class which is meant
     * to be passed in. I will code in a rigid body class soon
    */
     virtual void addForce(RigidBody* rigidBody) = 0;
};