#include "ShaderProgram.hpp"
#include <cstdio>
#include <cstdlib>
#include <stdlib.h>

GLuint shader::compile(const char* path, GLenum type) {
    FILE* file = fopen(path, "rb");
    if (!file) {
        fprintf(stderr, "[OpenGL] failed to open shader file: %s\n", path);
        return 0;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    rewind(file);

    char* buffer = (char*)malloc(length + 1);
    if (!buffer) {
        fprintf(stderr, "[OpenGL] failed to allocate memory for shader: %s\n", path);
        fclose(file);
        return 0;
    }

    size_t read_bytes = fread(buffer, 1, length, file);
    buffer[read_bytes] = '\0';

    fclose(file);

    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &buffer, 0);
    glCompileShader(shader);

    free(buffer);

    GLint info;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &info);
    if (!info) {
        char info_log[512];
        glGetShaderInfoLog(shader, 512, nullptr, info_log);
        fprintf(stderr, "[GL] shader compilation failed: %s\n", info_log);
        return 0;
    }

    return shader;
}

ShaderProgram::ShaderProgram(std::initializer_list<GLuint> shaders) {
    program = glCreateProgram();
    for (GLuint shader : shaders) glAttachShader(program, shader);
    glLinkProgram(program);

    GLint info;
    glGetProgramiv(program, GL_LINK_STATUS, &info);
    if (!info) {
        char info_log[512];
        glGetProgramInfoLog(program, 512, nullptr, info_log);
        fprintf(stderr, "[GL] shader linking failed: %s\n", info_log);
        exit(EXIT_FAILURE);
    }
}

void ShaderProgram::use() const {
    glUseProgram(program);
}