#pragma once

#include "ShaderProgram.hpp"
#include "render/Scene.hpp"
#include <glm/glm.hpp>

class GeometryProgram : public ShaderProgram {
    GLint loc_MV, loc_MVP, loc_NM;
public:
    GeometryProgram();
    void set(const glm::mat4& MV, const glm::mat4& MVP, const glm::mat3& NM) const;
    void draw(const Scene& scene, const glm::dmat4& V, const glm::dmat4& VP) const;
};