#define GLM_ENABLE_EXPERIMENTAL

#include "WorldObjectRenderer.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>


// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <glm/gtx/string_cast.hpp>

WorldObjectRenderer::WorldObjectRenderer() : 
    shaderProgram("../../src/shaders/vertex.vs", "../../src/shaders/fragment.fs")
    {}

void WorldObjectRenderer::initRenderData(){
    unsigned int VBO, EBO;  
    glGenVertexArrays(1, &VAO);
  
    // Cube
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glBindVertexArray(VAO);
    
    // Vertex data
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Index data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
}


void WorldObjectRenderer::draw(glm::mat3 cubeRotationMatrix, glm::mat4 testmodel, glm::vec3 cubePosition, glm::mat4 &model){
    shaderProgram.use();
    glBindVertexArray(VAO);
    
    int colorLoc = glGetUniformLocation(shaderProgram.ID, "color");
    glUniform4f(colorLoc, 0.0, 0.0, 1.0 , 1.0);
    
    
    glm::mat4 rotation = glm::mat4(cubeRotationMatrix);
    glm::mat4 translation = glm::mat4(1.0f); 
    /*
        testmodel already placed the coordinates from object to world.
        This translation right now is currently working in the world coordinates.
        And it is for rendering the object after the physics has occurred.
    */
    translation = glm::translate(testmodel, cubePosition);
    
    glm::mat4 newModel = translation * rotation;
    
    int modelLoc = glGetUniformLocation(shaderProgram.ID, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(newModel));   
    model = newModel;
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
