// ****
#include <filesystem>
#include <iostream>
#include "shader.hpp"

// Math libraries
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


// ****
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.hpp"




void processInput(GLFWwindow *window);

int main()
{
    glfwInit();

    GLFWwindow* window = glfwCreateWindow(800,600,"Test",nullptr,nullptr);

    glfwMakeContextCurrent(window);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    Shader shaderProgram("../../src/shaders/vertex.vs", "../../src/shaders/fragment.fs");

    float vertices[] = {
        -0.5f, 0.5f, 0.0f, // top left corner
        -0.5f, -0.5f, 0.0f, // bottom left corner
        0.5f, 0.5f, 0.0f, // top right corner
        0.5f, -0.5f, 0.0f // bottom right corner
    };

    unsigned int indices[] = {
        0, 1, 2,
        3, 1, 2
    };

    unsigned int VAO, VBO, EBO;  
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &VAO);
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

    
    while(!glfwWindowShouldClose(window)){
        // process user input
        processInput(window);

        shaderProgram.use();
                
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
     }
}

void processInput(GLFWwindow *window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}