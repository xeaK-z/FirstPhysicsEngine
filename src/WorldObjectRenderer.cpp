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
    shaderProgram("../../src/shaders/vertex.vs", "../../src/shaders/fragment.fs"),
    forceShader("../../src/shaders/force/vertex.vs", "../../src/shaders/fragment.fs")
    {
        /** Calculate matrixes view and projection for rendering pipeline.
         *  We don't calculate model matrix as it varies for each world object.
         *  For instance force takes a different model matrix for rendering.
         *  compared to a cube.
         */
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

        shaderProgram.use();
        // shader Program
        int viewLoc = glGetUniformLocation(shaderProgram.ID, "view");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

        int projectionLoc = glGetUniformLocation(shaderProgram.ID, "projection");
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
        forceShader.use();
        // force Shader
        int viewLoc2 = glGetUniformLocation(forceShader.ID, "view");
        glUniformMatrix4fv(viewLoc2, 1, GL_FALSE, glm::value_ptr(view));

        int projectionLoc2 = glGetUniformLocation(forceShader.ID, "projection");
        glUniformMatrix4fv(projectionLoc2, 1, GL_FALSE, glm::value_ptr(projection));
    }

void WorldObjectRenderer::initRenderData(){
    initCubeData();
    initLineData();
}


void WorldObjectRenderer::draw(WorldObject &worldObject){
    worldObject.calculateTransformMatrix();
    glm::mat4 transformMatrix = worldObject.transformMatrix;
    RenderType renderType = worldObject.renderType;
    shaderProgram.use();
    int colorLoc = glGetUniformLocation(shaderProgram.ID, "color");
    int modelLoc = glGetUniformLocation(shaderProgram.ID, "model");
    switch(renderType){
        case RenderType::CUBE:
        
            glBindVertexArray(VAO);
    
            glUniform4f(colorLoc, 0.0, 0.0, 1.0 , 1.0);
        
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(transformMatrix));   
            
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

            glBindVertexArray(COMVAO);
            glUniform4f(colorLoc, 1.0, 0.0, 0.0 , 1.0);
            glDrawArrays(GL_POINTS, 0, 1);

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

        case RenderType::VECTOR:

            break;
    }
}

void WorldObjectRenderer::drawForce(float model[6]){
    this->initVectorData(model);
    forceShader.use();
    int colorLoc = glGetUniformLocation(forceShader.ID, "color");
    glUniform4f(colorLoc, 1.0, 0.0, 0.0 , 1.0);
    glBindVertexArray(VectorVAO);
    glDrawArrays(GL_LINES, 0, 2);
}

void WorldObjectRenderer::drawCOM(){
    shaderProgram.use();
    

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

void WorldObjectRenderer::initVectorData(float model[6]){
    
    unsigned int VBOForFloor;
    glGenVertexArrays(1, &VectorVAO);
    glGenBuffers(1, &VBOForFloor);

    glBindVertexArray(VectorVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBOForFloor);
    glBufferData(GL_ARRAY_BUFFER, 6 * sizeof(float),  model, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}


