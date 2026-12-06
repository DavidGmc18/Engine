#version 460 core

uniform mat4 MV;
uniform mat4 MVP;
uniform mat3 NM;

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;
layout (location = 2) in vec4 aTan;
layout (location = 3) in vec2 aUV;

out vec3 norm;
out vec4 tangent;
out vec2 UV;

void main() {
    norm = NM * aNorm;
    tangent = vec4(
        mat3(MV) * aTan.xyz,
        aTan.w * sign(determinant(mat3(MV)))
    );
    UV = aUV;
    gl_Position = MVP * vec4(aPos, 1.0);
}