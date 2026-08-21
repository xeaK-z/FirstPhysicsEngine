#define GLM_ENABLE_EXPERIMENTAL

// ****
#include <filesystem>
#include <iostream>
#include <memory>
#include "shader.hpp"

// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//
#include "World.hpp"
#include "WorldObject.hpp"
#include "WorldObjectRenderer.hpp"

#include "PhysicsEngine.hpp"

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
#include "String"

/*-------------------------------------------*/
#include "shader.hpp"

bool pause = true;

void processInput(GLFWwindow *window);

World::World(){
    
    glfwInit();

    window = glfwCreateWindow(800,600,"Test",nullptr,nullptr);

    glfwMakeContextCurrent(window);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    
    glEnable(GL_PROGRAM_POINT_SIZE);

    worldRenderer = std::make_unique<WorldObjectRenderer>();

};

void World::addObject(WorldObject &object){
    worldObjects.push_back(&object);
}

std::string objectTypeToString(RenderType type) {
    switch (type) {
        case RenderType::CUBE:
            return "Cube";
        case RenderType::LINE:
            return "Plane";
        case RenderType::VECTOR:
            return "Sphere";
        default:
            return "Unknown";
    }
}

void World::startSimulation()
{   
    PhysicsEngine physicsEngine;
    
    WorldObject cube(RenderType::CUBE);  
    cube.createRigidBody(); 

    WorldObject cube2(RenderType::CUBE);
    cube.createRigidBody();
 
    cube2.position = glm::vec3(-2,2,0);
    cube2.createRigidBody();
  
    WorldObject line(RenderType::LINE);
   // WorldObjectRenderer worldRenderer;   
    line.position = glm::vec3(0, -1.5 ,0);
    
    worldRenderer->initRenderData();

    
    glm::vec3 forceToApplyAt = glm::vec3(-0.3f, 0.5f, 0.0f); // in object coords
    glm::vec3 forceToApply = glm::vec3(50,-10, 0) ; // end point
    WorldObject forceToDisplay(RenderType::VECTOR);
    
    double lastFrame = 0;

    int colorLoc = glGetUniformLocation(worldRenderer->shaderProgram.ID, "color");

    glUniform4f(colorLoc, 0.0, 0.0, 1.0 , 1.0);
    
    /**
     * Create force generators
     * 
     */
    
    LinearForce linearForce;
    linearForce.force = forceToApply;
    
   
    this->addObject(cube);
    this->addObject(line);
    this->addObject(cube2);
    for(WorldObject *obj: this->worldObjects){
        std::string name = objectTypeToString(obj->renderType);
        std::cout << name << "\n";
    }
    /**  
     * Add in the force were applying as of right now.
     * This will be changed soon to include user input.
    **/
    linearForce.addForceAtPoint(&cube.rigidBody.value(), forceToApplyAt);
    linearForce.addForceAtPoint(&cube2.rigidBody.value(), forceToApplyAt);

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
          
        // If its not paused, calculate the physics.
        // If its not paused, calculate the physics for every world object that has a rigid body.
        if(!pause){
            for(WorldObject* obj: this->worldObjects){
                  physicsEngine.updateObject(obj, deltaTime);
            }   
        }
        
        //  Render world objects after physics calculation
       
        // render cube
        cube.calculateTransformMatrix(cube.rotationMatrix, cube.position);
        worldRenderer->draw(cube.transformMatrix, cube.renderType);
        // render force
        forceToDisplay.position = cube.transformMatrix * glm::vec4(forceToApplyAt, 1 );
        glm::vec3 endpoint = forceToDisplay.position + forceToApply;
        
        float verticesForForce[6] = {forceToDisplay.position.x, forceToDisplay.position.y, forceToDisplay.position.z,
                                endpoint.x, endpoint.y, endpoint.z}; 

           
        worldRenderer->drawForce(verticesForForce);
        // render centrePoint of cube
        worldRenderer->drawCOM();
       
        // render floor
        worldRenderer->draw(glm::mat4(1.0f), line.renderType);

        //check for collisions

        unsigned int contactCount = 0;

        // calculate contact basis
        physicsEngine.resolveCollisions(line, cube);
        /*
            contactPoints[contactCount] = worldPosOfVertex;
            contactCount++;
            }
            z = z + 3;
        */
      /*
       for(unsigned int i = 0; i < contactCount; i++){
        std::cout << "CONTACT NUMBER" << i + 1<< "\n";
        std::cout << contactPoints[i].x << ", "
          << contactPoints[i].y << ", "
          << contactPoints[i].z << '\n';
       }
          */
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