#include "shader.hpp"

// Math libraries
#include <glm/glm.hpp>

class WorldObjectRenderer{
    
    public:
        Shader shaderProgram;
        float vertices[12] = {
        -0.5f, 0.5f, 0.0f, // top left corner
        -0.5f, -0.5f, 0.0f, // bottom left corner
        0.5f, 0.5f, 0.0f, // top right corner
        0.5f, -0.5f, 0.0f // bottom right corner
          };

        unsigned int indices[6] = {
        0, 1, 2,
        3, 1, 2
        };
        unsigned int VAO;
        unsigned int COMVAO; // centre of mass
        WorldObjectRenderer();

        void initRenderData();
        void draw(glm::mat4 transformMatrix);
        void drawCOM();

    private:
        
};