#define GLM_ENABLE_EXPERIMENTAL

#include "WorldObjectRenderer.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "RenderType.hpp"
// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <glm/gtx/string_cast.hpp>

WorldObjectRenderer::WorldObjectRenderer() : 
    shaderProgram("../../src/shaders/vertex.vs", "../../src/shaders/fragment.fs")
    {}

void WorldObjectRenderer::initRenderData(){
    initCubeData();
    initLineData();
    /*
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

    float centrePoint[] = {0.0f, 0.0f, 0.0f};
    unsigned int originPointVBO;
    glGenVertexArrays(1, &COMVAO);
    glGenBuffers(1, &originPointVBO);
    
    glBindVertexArray(COMVAO);
    glBindBuffer(GL_ARRAY_BUFFER, originPointVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(centrePoint), centrePoint, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    */
}


void WorldObjectRenderer::draw(glm::mat4 transformMatrix, RenderType renderType){
    shaderProgram.use();
    int colorLoc = glGetUniformLocation(shaderProgram.ID, "color");
    int modelLoc = glGetUniformLocation(shaderProgram.ID, "model");
    switch(renderType){
        case RenderType::CUBE:
            glBindVertexArray(VAO);
    
            glUniform4f(colorLoc, 0.0, 0.0, 1.0 , 1.0);
        
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(transformMatrix));   
            
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            break;
        
        case RenderType::LINE:
            glm::vec3 linePosition = glm::vec3(0, -1.5 ,0);
            
            glUniform4f(colorLoc, 0.0, 0.0, 1.0 , 1.0);
            glm::mat4 lineModel = glm::mat4(1.0f); 
            lineModel = glm::translate(lineModel, linePosition);
            glBindVertexArray(LineVAO);
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(lineModel));
            glDrawArrays(GL_LINES, 0, 2);
            break;
    }
    
    
    
}

void WorldObjectRenderer::drawCOM(){
    glBindVertexArray(COMVAO);
    int colorLoc = glGetUniformLocation(shaderProgram.ID, "color");
    glUniform4f(colorLoc, 1.0, 0.0, 0.0 , 1.0);
    glDrawArrays(GL_POINTS, 0, 1);

}

void WorldObjectRenderer::initCubeData(){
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

    float centrePoint[] = {0.0f, 0.0f, 0.0f};
    unsigned int originPointVBO;
    glGenVertexArrays(1, &COMVAO);
    glGenBuffers(1, &originPointVBO);
    
    glBindVertexArray(COMVAO);
    glBindBuffer(GL_ARRAY_BUFFER, originPointVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(centrePoint), centrePoint, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

void WorldObjectRenderer::initLineData(){
    float verticesForLine[] = {
        -5.0f, 0.0f, 0.0f,
        5.0f, 0.0f, 0.0f
    };

    unsigned int VBOForFloor;
    glGenVertexArrays(1, &LineVAO);
    glGenBuffers(1, &VBOForFloor);

    glBindVertexArray(LineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBOForFloor);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesForLine), verticesForLine, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}


