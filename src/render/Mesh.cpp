#include "Mesh.hpp"

Mesh::Mesh(std::initializer_list<Vertex> vertices, std::initializer_list<u32> indices, GLuint albedo, GLuint normal, GLuint metallic, GLuint roughness)
: count(indices.size()), albedo(albedo), normal(normal), metallic(metallic), roughness(roughness) {
    glCreateVertexArrays(1, &VAO);
    glCreateBuffers(1, &VBO);
    glCreateBuffers(1, &EBO);

    glNamedBufferStorage(VBO, vertices.size() * sizeof(Vertex), vertices.begin(), 0);
    glNamedBufferStorage(EBO, indices.size() * sizeof(u32), indices.begin(), 0);

    glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(Vertex));

    glEnableVertexArrayAttrib(VAO, 0);
    glEnableVertexArrayAttrib(VAO, 1);
    glEnableVertexArrayAttrib(VAO, 2);
    glEnableVertexArrayAttrib(VAO, 3);

    glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, pos));
    glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, norm));
    glVertexArrayAttribFormat(VAO, 2, 4, GL_FLOAT, GL_FALSE, offsetof(Vertex, tan));
    glVertexArrayAttribFormat(VAO, 3, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, uv));

    glVertexArrayAttribBinding(VAO, 0, 0);
    glVertexArrayAttribBinding(VAO, 1, 0);
    glVertexArrayAttribBinding(VAO, 2, 0);
    glVertexArrayAttribBinding(VAO, 3, 0);

    glVertexArrayElementBuffer(VAO, EBO);
}

Mesh::~Mesh() {
    glDeleteBuffers(1, &EBO);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}

void Mesh::draw() const {
    glBindVertexArray(VAO);
    glBindTextureUnit(0, albedo);
    glBindTextureUnit(1, normal);
    glBindTextureUnit(2, metallic);
    glBindTextureUnit(3, roughness);
    glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr);
}