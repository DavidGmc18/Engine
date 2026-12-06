#pragma once

#include "render/Vertex.hpp"
#include <glad/glad.h>
#include <initializer_list>
#include <types.hpp>

class Mesh {
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint EBO = 0;
    usize count = 0;
    GLuint albedo, normal, metallic, roughness;

public:
    Mesh(std::initializer_list<Vertex> vertices, std::initializer_list<u32> indices, GLuint albedo, GLuint normal, GLuint metallic, GLuint roughness);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;
};