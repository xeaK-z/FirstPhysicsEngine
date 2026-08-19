#define GLM_ENABLE_EXPERIMENTAL

// ****
#include <filesystem>
#include <iostream>
#include "shader.hpp"

// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//
#include "WorldObject.hpp"
#include "WorldObjectRenderer.hpp"

// ****
#include <glm/gtx/string_cast.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "RigidBody.hpp"

/* Force Generators */
#include "LinearForce.hpp"
#include "GravityForce.hpp"

/* Force Accumulators*/
#include "ForceAccumulator.hpp"
#include "TorqueAccumulator.hpp"
#include "LinearAccumulator.hpp"

/*-------------------------------------------*/
#include "shader.hpp"

bool pause = true;

void processInput(GLFWwindow *window);


int main()
{
    glfwInit();

    GLFWwindow* window = glfwCreateWindow(800,600,"Test",nullptr,nullptr);

    glfwMakeContextCurrent(window);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    
    glEnable(GL_PROGRAM_POINT_SIZE);
    //Shader shaderProgram("../../src/shaders/vertex.vs", "../../src/shaders/fragment.fs");

    WorldObject cube(RenderType::CUBE);  
    cube.createRigidBody(); 

    WorldObject line(RenderType::LINE);
    WorldObjectRenderer worldRenderer;   
    line.position = glm::vec3(0, -1.5 ,0);
    
    worldRenderer.initRenderData();
    
    glm::vec3 forceToApplyAt = glm::vec3(-0.3f, 0.5f, 0.0f); // in object coords
    glm::vec3 forceToApply = glm::vec3(2,-1, 0); // end point
    WorldObject forceToDisplay(RenderType::VECTOR);
    
    glm::vec3 normalVector = glm::vec3(0,1,0);
    float restitution = 0.6f;
    
    double lastFrame = 0;

    int colorLoc = glGetUniformLocation(worldRenderer.shaderProgram.ID, "color");

    glUniform4f(colorLoc, 0.0, 0.0, 1.0 , 1.0);
    
    glm::mat3 cubeRotationMatrix = glm::mat3(1.0f); 
    glm::vec3 axisOfRotation = glm::vec3(0,0,1);
    glm::vec3 localAngularVelocity = axisOfRotation ;

    /**
     * Create force generators
     * 
     */
    
    GravityForce gravityForce;
    LinearForce linearForce;
    gravityForce.mass = cube.rigidBody->mass;
    linearForce.force = forceToApply;
    /**  
     * Create a force accumulator to keep track of all forces 
     * Add in the force were applying as of right now
     * Only add the forces in once
    **/

  //  linearForce.addForceAtPoint(&rigidBody, forceToApplyAt);
   // gravityForce.addForce(&rigidBody);
    
    float inertiaTensor = (1.0f/6.0f) * cube.rigidBody->mass * 1; // in terms of body space
    float inverseTensor = 1/inertiaTensor;
    //std::cout << inverseTensor;
    //inital angular velocity and acceleration set to 0
    glm::vec3 angularVelocity = glm::vec3(0,0,0);
    glm::vec3 angularAcceleration = glm::vec3(0,0,0);
    
    while(!glfwWindowShouldClose(window)){
        
        glm::vec3 contactPoints[4];
        double currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // process user input
        processInput(window);

         // clear the colorbuffer
        
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // calculate physics
        
       
        
        /* If its not paused, calculate the physics.
        */
        if(!pause){
            glm::vec3 accumulatedForce = cube.rigidBody->linearAccumulator.sumForces();
            cube.rigidBody->acceleration = accumulatedForce * cube.rigidBody->inverseMass;

            cube.position = cube.position + cube.rigidBody->velocity * deltaTime;
            cube.rigidBody->velocity = cube.rigidBody->velocity + cube.rigidBody->acceleration * deltaTime;
            
            glm::vec3 accumulatedTorqueForce = cube.rigidBody->torqueAccumulator.sumForces();
            
            angularAcceleration = (inverseTensor *  accumulatedTorqueForce);
            angularVelocity = angularVelocity + (angularAcceleration * deltaTime);

            glm::vec3 col1 = cubeRotationMatrix[0];
            glm::vec3 col2 = cubeRotationMatrix[1];
            glm::vec3 col3 = cubeRotationMatrix[2];

            
            glm::vec3 new_col1 = glm::cross(angularVelocity, col1);
            glm::vec3 new_col2 = glm::cross(angularVelocity, col2);
            glm::vec3 new_col3 = glm::cross(angularVelocity, col3);

            glm::mat3 derivativeRotationMatrix = glm::mat3(new_col1, new_col2, new_col3);
            
            cubeRotationMatrix += derivativeRotationMatrix * deltaTime;


                /*
                Normalize the new vectors as because the angular Velocity gets bigger, 
                the resulting cross product vector get larger thus losing its
                orthonormal properties which can break the cube.

                A good solution is to switch to quarternions to represent orientation 
                instead.
            */
            cubeRotationMatrix[0] = glm::normalize(cubeRotationMatrix[0]);
            cubeRotationMatrix[1] = glm::normalize(cubeRotationMatrix[1]);
            cubeRotationMatrix[2] = glm::normalize(cubeRotationMatrix[2]);
        }
        
        /**  Render world objects after physics calculation
        */
       
        // render cube
        cube.calculateTransformMatrix(cubeRotationMatrix, cube.position);
        worldRenderer.draw(cube.transformMatrix, cube.renderType);
        // render force
        forceToDisplay.position = cube.transformMatrix * glm::vec4(forceToApplyAt, 1 );
        glm::vec3 endpoint = forceToDisplay.position + forceToApply;
        
        float verticesForForce[6] = {forceToDisplay.position.x, forceToDisplay.position.y, forceToDisplay.position.z,
                                endpoint.x, endpoint.y, endpoint.z}; 

           
        worldRenderer.drawForce(verticesForForce);
        // render centrePoint of cube
        worldRenderer.drawCOM();
       
        // render floor
        worldRenderer.draw(glm::mat4(1.0f), line.renderType);

        // collision line and cube 
        // n . p = d
        float plane_distance = line.position.y;
        
        int numOfVertices = std::size(cube.vertices) / 3;
        
        unsigned int z = 0;
        unsigned int contactCount = 0;

        // calculate contact basis
        glm::vec3 contactNormal = normalVector;
        
        for(unsigned int i = 0; i < numOfVertices; i++){
            glm::vec4 worldPosOfVertex = cube.transformMatrix * glm::vec4(cube.vertices[z], cube.vertices[z+1], cube.vertices[z+2], 1.0f);
            float distanceOfVertexAndPlane = glm::dot(normalVector, glm::vec3(worldPosOfVertex.x, worldPosOfVertex.y, worldPosOfVertex.z) - plane_distance);

            // if a vertex collides with the floor
             if(distanceOfVertexAndPlane < 0){
            /*
                Create a basis matrix in which it stores the axes of the contact coordinate system
                X axis is direction of the contact normal (contactNormal).
            */
            contactNormal = glm::normalize(contactNormal); 
            glm::vec3 yAxis = glm::vec3(1,0,0);
            glm::vec3 zAxis = glm::cross(yAxis, contactNormal);
            zAxis = glm::normalize(zAxis);
            yAxis = glm::cross(zAxis, contactNormal);
            glm::mat3 basisMatrix = glm::mat3(contactNormal, yAxis, zAxis);
            
            // linear transformation matrix to convert world --> contact coords
            glm::mat3 inverseBasisMatrix = glm::transpose(basisMatrix);
            
            glm::vec3 relativeContactPositionToObjectOrigin = worldPosOfVertex - (cube.transformMatrix * glm::vec4(0,0,0,1));
           // std::cout <<  "NORmAL VELOCITY:: " << relativeContactPositionToObjectOrigin.x << ", " << relativeContactPositionToObjectOrigin.y << ", " << relativeContactPositionToObjectOrigin.z << "\n";
            glm::vec3 torquePerUnitImpulse = glm::cross(relativeContactPositionToObjectOrigin, contactNormal);
            glm::vec3 angularVelocityPerUnitImpulse = inverseTensor * torquePerUnitImpulse;
            glm::vec3 linearVelocityFromAngularVelocity = glm::cross(angularVelocityPerUnitImpulse, relativeContactPositionToObjectOrigin);
            glm::vec3 velocityPerUnitImpulse = inverseBasisMatrix * linearVelocityFromAngularVelocity;
            float deltaVelocity = velocityPerUnitImpulse.x;
         
        //     std::cout <<  "velocity per unit:: " << velocityPerUnitImpulse.x << ", " << velocityPerUnitImpulse.y << ", " << velocityPerUnitImpulse.z << "\n";
           // float deltaVelocity = glm::dot(linearVelocityFromAngularVelocity, contactNormal);

            deltaVelocity += cube.rigidBody->inverseMass;
            
            glm::vec3 testVelocity = glm::cross(angularVelocity, relativeContactPositionToObjectOrigin);
            testVelocity += cube.rigidBody->velocity;
       //      std::cout <<  "NORmAL VELOCITY:: " << testVelocity.x << ", " << testVelocity.y << ", " << testVelocity.z << "\n";
            glm::vec3 contactVelocity = inverseBasisMatrix * testVelocity;
       
            if(contactVelocity.x < 0.0f){
            
            float desiredDeltaVelocity = -contactVelocity.x * (1 + restitution);

            glm::vec3 impulseContact;
            impulseContact.x = desiredDeltaVelocity/deltaVelocity;
            impulseContact.y = 0;
            impulseContact.z = 0;

            
            glm::vec3 impulseWorld = basisMatrix * impulseContact;
            glm::vec3 impulsiveTorque = glm::cross(relativeContactPositionToObjectOrigin, impulseWorld);
            glm::vec3 angularVelocityChange = inverseTensor * impulsiveTorque;
           // std::cout <<  "ANGULAR VELOCITY:: " << angularVelocityChange.x << ", " << angularVelocityChange.y << ", " << angularVelocityChange.z << "\n";
            cube.rigidBody->velocity = cube.rigidBody->velocity + impulseWorld * cube.rigidBody->inverseMass;
            angularVelocity = angularVelocity + angularVelocityChange;
           
        }

        /*    if(separatingVelocity < 0){

            float newSepVelocity = -separatingVelocity * restitution;
            float deltaVelocity = newSepVelocity - separatingVelocity;

            float impulse = deltaVelocity / inverseMass;
            glm::vec3 impulseAppliedToContactNormal = normalVector * impulse;
        //    std::cout << impulseAppliedToContactNormal.x << ", " << impulseAppliedToContactNormal.y << ", " << impulseAppliedToContactNormal.z << "\n";
           Velocity = Velocity + impulseAppliedToContactNormal * inverseMass;
        }*/



            contactPoints[contactCount] = worldPosOfVertex;
            contactCount++;
            }
            z = z + 3;
        }


        //   glm::vec4 worldPos = model * glm::vec4(vertices[3], vertices[4], vertices[5], 1.0f);
       // float test = glm::dot(normalVector, glm::vec3(worldPos.x, worldPos.y, worldPos.z) - plane_distance);
      //  std::cout << test << '\n';

        
      /*
       for(unsigned int i = 0; i < contactCount; i++){
        std::cout << "CONTACT NUMBER" << i + 1<< "\n";
        std::cout << contactPoints[i].x << ", "
          << contactPoints[i].y << ", "
          << contactPoints[i].z << '\n';
       }
          */
          
         
        cube.rigidBody->linearAccumulator.clearForces();
        gravityForce.addForce(&cube.rigidBody.value());
        cube.rigidBody->torqueAccumulator.clearForces();
        glfwSwapBuffers(window);   
        glfwPollEvents();
     }
      
}

bool spaceWasPressed = false;

void processInput(GLFWwindow *window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    else if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !spaceWasPressed){
        pause = !pause;
    }
    spaceWasPressed = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
        
}