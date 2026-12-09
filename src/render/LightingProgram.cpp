#include "LightingProgram.hpp"
#include <glm/gtc/type_ptr.hpp>

LightingProgram::LightingProgram(): ShaderProgram({
    shader::compile("shader/lighting.vert", GL_VERTEX_SHADER),
    shader::compile("shader/lighting.frag", GL_FRAGMENT_SHADER)
}) {
    loc_invP = glGetUniformLocation(program, "invP");
    glCreateVertexArrays(1, &VAO);
}

LightingProgram::~LightingProgram() {
    glDeleteVertexArrays(1, &VAO);
}

void LightingProgram::set(const glm::mat4& invP) const {
    glProgramUniformMatrix4fv(program, loc_invP, 1, GL_FALSE, glm::value_ptr(invP));
}

void LightingProgram::draw() const {
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}