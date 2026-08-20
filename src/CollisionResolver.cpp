#include "CollisionResolver.hpp"
#include "WorldObject.hpp"
#include "Contact.hpp"

// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void CollisionResolver::resolve(Contact contact, WorldObject *cube){
    glm::vec3 torquePerUnitImpulse = glm::cross(contact.relativeContactPositionToObjectOrigin, contact.contactNormal);
    glm::vec3 angularVelocityPerUnitImpulse = cube->rigidBody->inverseTensor * torquePerUnitImpulse;
    glm::vec3 linearVelocityFromAngularVelocity = glm::cross(angularVelocityPerUnitImpulse, contact.relativeContactPositionToObjectOrigin);
    glm::vec3 velocityPerUnitImpulse = contact.inverseBasisMatrix * linearVelocityFromAngularVelocity;
    float deltaVelocity = velocityPerUnitImpulse.x;
    deltaVelocity += cube->rigidBody->inverseMass;
    
    glm::vec3 testVelocity = glm::cross(cube->rigidBody->angularVelocity, contact.relativeContactPositionToObjectOrigin);
    testVelocity += cube->rigidBody->velocity;
    glm::vec3 contactVelocity = contact.inverseBasisMatrix * testVelocity;
    
    // check if object is moving into the surface
    if(contactVelocity.x < 0.0f){
    
    float desiredDeltaVelocity = -contactVelocity.x * (1 + contact.restitution);

    glm::vec3 impulseContact;
    impulseContact.x = desiredDeltaVelocity/deltaVelocity;
    impulseContact.y = 0;
    impulseContact.z = 0;

    
    glm::vec3 impulseWorld = contact.basisMatrix * impulseContact;
    glm::vec3 impulsiveTorque = glm::cross(contact.relativeContactPositionToObjectOrigin, impulseWorld);
    glm::vec3 angularVelocityChange = cube->rigidBody->inverseTensor * impulsiveTorque;

    cube->rigidBody->velocity = cube->rigidBody->velocity + impulseWorld * cube->rigidBody->inverseMass;
    cube->rigidBody->angularVelocity = cube->rigidBody->angularVelocity + angularVelocityChange;
    }
}