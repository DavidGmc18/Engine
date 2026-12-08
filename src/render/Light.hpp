#pragma once

#include <glm/glm.hpp>
#include <glad/glad.h>
#include <vector>

struct Light {
    glm::vec4 pos = {};
    glm::vec4 intensity = {};
    Light() = default;
    Light(glm::vec3 pos, glm::vec3 intensity): pos(glm::vec4(pos, 1)), intensity(glm::vec4(intensity, 1)) {}
};

class LightBuffer {
    GLuint ssbo = 0;
    std::vector<Light> view_lights;

public:
    LightBuffer();
    ~LightBuffer();

    LightBuffer(const LightBuffer&) = delete;
    LightBuffer& operator=(const LightBuffer&) = delete;

    void update(const std::vector<Light>& lights, const glm::mat4& view);
    void bind(GLuint binding) const;
};