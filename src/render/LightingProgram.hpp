#pragma once

#include "ShaderProgram.hpp"
#include <glm/glm.hpp>

class LightingProgram : public ShaderProgram {
    GLint loc_invP;
public:
    LightingProgram();
    void set(const glm::mat4& invP) const;
};