// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Contact.hpp"

/** temporary algorithm
 *  this will change soon
 */

void Contact::calculateBasisMatrix(){
    /*
        Create a basis matrix in which it stores the axes of the contact coordinate system
        X axis is direction of the contact normal (contactNormal).
    */
    contactNormal = glm::normalize(contactNormal); 
    glm::vec3 yAxis = glm::vec3(1,0,0);
    glm::vec3 zAxis = glm::cross(yAxis, contactNormal);
    zAxis = glm::normalize(zAxis);
    yAxis = glm::cross(zAxis, contactNormal);
    basisMatrix = glm::mat3(contactNormal, yAxis, zAxis);

    inverseBasisMatrix = glm::transpose(basisMatrix);
}