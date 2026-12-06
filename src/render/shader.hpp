#pragma once

#include <glad/glad.h>
#include <initializer_list>

namespace shader {
    GLuint compile(const char* path, GLenum type);
    GLuint link(std::initializer_list<GLuint> shaders);
};