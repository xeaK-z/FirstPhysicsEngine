#pragma once

#include "shader.hpp"

#include "RenderType.hpp"
#include "WorldObject.hpp"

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
        unsigned int LineVAO;
        unsigned int COMVAO; // centre of mass
        unsigned int VectorVAO;
        WorldObjectRenderer();
        /** Initalize render data for all world object render types. 
         *  In other words the renderer has the recipes in rendering
         *  a cube/line. 
         */
        void initRenderData();
        void draw(glm::mat4 transformMatrix, RenderType renderType);
        void drawForce(float model[10]);
        void drawCOM();

    private:
        Shader forceShader;

        void initCubeData();
        void initLineData();
        void initVectorData(float model[10]);
        
};