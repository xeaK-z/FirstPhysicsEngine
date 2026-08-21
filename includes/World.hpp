#include "WorldObjectRenderer.hpp"
#include "WorldObject.hpp"
#include <memory>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
class World{
    public:
        std::vector<WorldObject*> worldObjects;
        /** Initialize the world. Here, it creates a window and give its context
         *  This allows the WorldObjectRenderer object to be created and function
         *  as a renderer for the world.
         */ 
        World();
        std::unique_ptr<WorldObjectRenderer> worldRenderer;
        void addObject(WorldObject &object);
        void removeObject();
        /** Window for objects to be rendered into
         */
        GLFWwindow* window;
        void startSimulation();
};