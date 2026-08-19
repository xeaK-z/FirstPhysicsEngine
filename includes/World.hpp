#include "WorldObjectRenderer.hpp"
#include <memory>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
class World{
    public:
        /** Initialize the world. Here, it creates a window and give its context
         *  This allows the WorldObjectRenderer object to be created and function
         *  as a renderer for the world.
         */ 
        World();
        std::unique_ptr<WorldObjectRenderer> worldRenderer;
        
        /** Window for objects to be rendered into
         */
        GLFWwindow* window;
        void startSimulation();
};