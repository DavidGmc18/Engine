#pragma once

#include <glad/glad.h>
#include <initializer_list>

namespace shader {
    GLuint compile(const char* path, GLenum type);
}

class ShaderProgram {
protected:
    GLuint program = 0;
public:
    ShaderProgram(std::initializer_list<GLuint> shaders);
    void use() const;
};