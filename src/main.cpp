#include <glad/glad.h>
#include <GLFW/glfw3.h>

void processInput(GLFWwindow *window);

int main()
{
    glfwInit();

    GLFWwindow* window = glfwCreateWindow(800,600,"Test",nullptr,nullptr);

    glfwMakeContextCurrent(window);


    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

     while(!glfwWindowShouldClose(window)){
        processInput(window);
        glfwSwapBuffers(window);
        glfwPollEvents();
     }
}

void processInput(GLFWwindow *window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}