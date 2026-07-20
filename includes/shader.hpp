#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <iostream>

class Shader{
    public:
        // The Program ID
        unsigned int ID;
        // contructor reads and builds the shader
        Shader(const char* vextexPath, const char* fragmentPath);

        void use();
        //utility uniform functions
        void setBool(const std::string &name, bool value) const;
        void setInt(const std::string &name, int value) const;
        void setFloat(const std::string &name, float value) const;      
        void setColor(const std::string &name, float x, float y, float z, float w) const;
};


#endif