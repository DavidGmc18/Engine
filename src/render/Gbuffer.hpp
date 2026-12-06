#pragma once

#include <glad/glad.h>

class Gbuffer {
    GLuint FBO = 0;
    int w, h, s;

    GLuint albedo = 0;
    GLuint normal = 0;
    GLuint metallic = 0;
    GLuint roughness = 0;
    GLuint depth = 0;

    void create_buffers();
    void destroy_buffers();

public:
    Gbuffer(int w, int h, int s);
    ~Gbuffer();

    Gbuffer(const Gbuffer&) = delete;
    Gbuffer& operator=(const Gbuffer&) = delete;

    void resize(int w, int h, int s = 0);

    void bind() const;
    void bind_textures() const;
};