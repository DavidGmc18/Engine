#include "LightBuffer.hpp"

LightBuffer::LightBuffer() {
    glCreateBuffers(1, &ssbo);
}

LightBuffer::~LightBuffer() {
    glDeleteBuffers(1, &ssbo);
}

void LightBuffer::update(const std::vector<Light>& lights, const glm::mat4& V) {
    view_lights.resize(lights.size());

    for (size_t i = 0; i < lights.size(); ++i) {
        view_lights[i].pos = V * lights[i].pos;
        view_lights[i].intensity = lights[i].intensity;
    }

    glNamedBufferData(
        ssbo,
        view_lights.size() * sizeof(Light),
        view_lights.data(),
        GL_DYNAMIC_DRAW
    );
}

void LightBuffer::bind(GLuint binding) const {
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, binding, ssbo);
}