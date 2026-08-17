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

bool pause = false;

void processInput(GLFWwindow *window);

int main()
{
    glfwInit();

    GLFWwindow* window = glfwCreateWindow(800,600,"Test",nullptr,nullptr);

    glfwMakeContextCurrent(window);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    
    glEnable(GL_PROGRAM_POINT_SIZE);
    //Shader shaderProgram("../../src/shaders/vertex.vs", "../../src/shaders/fragment.fs");

    float verticesForLine[] = {
        -5.0f, 0.0f, 0.0f,
        5.0f, 0.0f, 0.0f
    };

    WorldObject cube;   
    WorldObjectRenderer worldRenderer;        
    glm::vec3 cubePosition = glm::vec3(0, 1.5, 0);
    glm::vec3 linePosition = glm::vec3(0, -1.5 ,0);
    
    worldRenderer.initRenderData();
    /*
    unsigned int indices[] = {
        0, 1, 2,
        3, 1, 2
    };
    
    unsigned int VAO, VBO, EBO;  
    glGenVertexArrays(1, &VAO);
    
    // Cube
    
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glBindVertexArray(VAO);
    
    // Vertex data
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube.vertices), cube.vertices, GL_STATIC_DRAW);

    // Index data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    */

    // Centre Point
    float centrePoint[] = {0.0f, 0.0f, 0.0f};
    unsigned int originPointVAO, originPointVBO;
    glGenVertexArrays(1, &originPointVAO);
    glGenBuffers(1, &originPointVBO);
    

    glBindVertexArray(originPointVAO);
    glBindBuffer(GL_ARRAY_BUFFER, originPointVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(centrePoint), centrePoint, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Floor 
    unsigned int VAOForFloor, VBOForFloor;
    glGenVertexArrays(1, &VAOForFloor);
    glGenBuffers(1, &VBOForFloor);

    glBindVertexArray(VAOForFloor);
    glBindBuffer(GL_ARRAY_BUFFER, VBOForFloor);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesForLine), verticesForLine, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
   
    // Matrix Transformations
    // transform from object space to world space
    glm::mat4 testmodel = glm::mat4(1.0f); 
    testmodel = glm::translate(testmodel, cubePosition);
    
    glm::mat4 view = glm::lookAt(
    glm::vec3(0.0f, 0.0f, 5.0f),  // camera position in world
    glm::vec3(0.0f, 0.0f, 0.0f),  // looking at position in world
    glm::vec3(0.0f, 1.0f, 0.0f)   // up
    );

    glm::mat4 projection = glm::perspective(
    glm::radians(45.0f),
    800.0f / 600.0f,
    0.1f,
    100.0f
    );

    worldRenderer.shaderProgram.use();

    int modelLoc = glGetUniformLocation(worldRenderer.shaderProgram.ID, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(testmodel));

    int viewLoc = glGetUniformLocation(worldRenderer.shaderProgram.ID, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    int projectionLoc = glGetUniformLocation(worldRenderer.shaderProgram.ID, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    glm::vec3 forceToApplyAt = {-0.3f, 0.5f, 0.0f};
    glm::vec3 forceToApply = glm::vec3(2,-1, 0);

    RigidBody rigidBody;
    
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
    gravityForce.mass = rigidBody.mass;
    linearForce.force = forceToApply;
    /**  
     * Create a force accumulator to keep track of all forces 
     * Add in the force were applying as of right now
     * Only add the forces in once
    **/

    linearForce.addForceAtPoint(&rigidBody, forceToApplyAt);
    gravityForce.addForce(&rigidBody);
    
    float inertiaTensor = (1.0f/6.0f) * rigidBody.mass * 1; // in terms of body space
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
        
        glm::vec3 accumulatedForce = rigidBody.linearAccumulator.sumForces();
        rigidBody.acceleration = accumulatedForce * rigidBody.inverseMass;

        
        
        if(!pause){
        
        cubePosition = cubePosition + rigidBody.velocity * deltaTime;
        rigidBody.velocity = rigidBody.velocity + rigidBody.acceleration * deltaTime;
       
        }
        
        glm::vec3 accumulatedTorqueForce = rigidBody.torqueAccumulator.sumForces();
        
        angularAcceleration = (inverseTensor *  accumulatedTorqueForce);
       // std::cout << angularAcceleration.x << ", " << angularAcceleration.y << ", " << angularAcceleration.z << "\n";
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

        // render cube
        glm::mat4 model;
      //  std::cout << "before: " << glm::to_string(model) << "\n";
        worldRenderer.draw(cubeRotationMatrix, testmodel, cubePosition, model);
      //  std::cout << "after: " << glm::to_string(model) << "\n";
      //  exit(0);
        /*
         worldRenderer.shaderProgram.use();
        glBindVertexArray(worldRenderer.VAO);
        glUniform4f(colorLoc, 0.0, 0.0, 1.0 , 1.0);
        glm::mat4 rotation = glm::mat4(cubeRotationMatrix);
        glm::mat4 translation = glm::mat4(1.0f); 
        translation = glm::translate(model, cubePosition);
        // outputmodel = model
        glm::mat4 model = translation * rotation;


       

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));   
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
       */
        
        // render centrePoint of cube
        glBindVertexArray(originPointVAO);
        glUniform4f(colorLoc, 1.0, 0.0, 0.0 , 1.0);
        glDrawArrays(GL_POINTS, 0, 1);

        // render line
        glUniform4f(colorLoc, 0.0, 0.0, 1.0 , 1.0);
        glm::mat4 lineModel = glm::mat4(1.0f); 
        lineModel = glm::translate(lineModel, linePosition);
        glBindVertexArray(VAOForFloor);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(lineModel));
        glDrawArrays(GL_LINES, 0, 2);
        
        // collision line and cube 
        // n . p = d
        float plane_distance = linePosition.y;
        
        int numOfVertices = std::size(cube.vertices) / 3;
        
        unsigned int z = 0;
        unsigned int contactCount = 0;

        // calculate contact basis
        glm::vec3 contactNormal = normalVector;
        
        for(unsigned int i = 0; i < numOfVertices; i++){
            glm::vec4 worldPosOfVertex = model * glm::vec4(cube.vertices[z], cube.vertices[z+1], cube.vertices[z+2], 1.0f);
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
            
            glm::vec3 relativeContactPositionToObjectOrigin = worldPosOfVertex - (model * glm::vec4(0,0,0,1));
           // std::cout <<  "NORmAL VELOCITY:: " << relativeContactPositionToObjectOrigin.x << ", " << relativeContactPositionToObjectOrigin.y << ", " << relativeContactPositionToObjectOrigin.z << "\n";
            glm::vec3 torquePerUnitImpulse = glm::cross(relativeContactPositionToObjectOrigin, contactNormal);
            glm::vec3 angularVelocityPerUnitImpulse = inverseTensor * torquePerUnitImpulse;
            glm::vec3 linearVelocityFromAngularVelocity = glm::cross(angularVelocityPerUnitImpulse, relativeContactPositionToObjectOrigin);
            glm::vec3 velocityPerUnitImpulse = inverseBasisMatrix * linearVelocityFromAngularVelocity;
            float deltaVelocity = velocityPerUnitImpulse.x;
         
        //     std::cout <<  "velocity per unit:: " << velocityPerUnitImpulse.x << ", " << velocityPerUnitImpulse.y << ", " << velocityPerUnitImpulse.z << "\n";
           // float deltaVelocity = glm::dot(linearVelocityFromAngularVelocity, contactNormal);

            deltaVelocity += rigidBody.inverseMass;
            
            glm::vec3 testVelocity = glm::cross(angularVelocity, relativeContactPositionToObjectOrigin);
            testVelocity += rigidBody.velocity;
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
            rigidBody.velocity = rigidBody.velocity + impulseWorld * rigidBody.inverseMass;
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
          
         
        rigidBody.linearAccumulator.clearForces();
        gravityForce.addForce(&rigidBody);
        rigidBody.torqueAccumulator.clearForces();
        glfwSwapBuffers(window);   
        glfwPollEvents();
     }
      
}

void processInput(GLFWwindow *window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    else if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        pause = !pause;
}