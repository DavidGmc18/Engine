#include "GeometryProgram.hpp"
#include <glm/gtc/type_ptr.hpp>

GeometryProgram::GeometryProgram(): ShaderProgram({
    shader::compile("shader/geometry.vert", GL_VERTEX_SHADER),
    shader::compile("shader/geometry.frag", GL_FRAGMENT_SHADER)
}) {
    loc_MV  = glGetUniformLocation(program, "MV");
    loc_MVP = glGetUniformLocation(program, "MVP");
    loc_NM  = glGetUniformLocation(program, "NM");
}

void GeometryProgram::set(const glm::mat4& MV, const glm::mat4& MVP, const glm::mat3& NM) const {
    glProgramUniformMatrix4fv(program, loc_MV, 1, GL_FALSE, glm::value_ptr(MV));
    glProgramUniformMatrix4fv(program, loc_MVP, 1, GL_FALSE, glm::value_ptr(MVP));
    glProgramUniformMatrix3fv(program, loc_NM, 1, GL_FALSE, glm::value_ptr(NM));
}

void GeometryProgram::draw(const Scene& scene, const glm::dmat4& V, const glm::dmat4& VP) const {
    for (const Scene::Object& object : scene.get_objects()) {
        if (!object.renderable) continue;
        glm::dmat4 MV = V * object.renderable->model;
        glm::dmat4 MVP = VP * object.renderable->model;
        glm::dmat3 NM = glm::transpose(glm::inverse(glm::dmat3(MV)));
        this->set(MV, MVP, NM);
        object.renderable->mesh.draw();
    }
}