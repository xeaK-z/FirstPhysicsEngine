#include <vector>

class WorldObject{
    public:
        float vertices[12] = {
        -0.5f, 0.5f, 0.0f, // top left corner
        -0.5f, -0.5f, 0.0f, // bottom left corner
        0.5f, 0.5f, 0.0f, // top right corner
        0.5f, -0.5f, 0.0f // bottom right corner
          };
        
      //  WorldObject(float vertices[], int size);

};