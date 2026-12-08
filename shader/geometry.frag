#version 460 core

in vec3 norm;
in vec4 tangent;
in vec2 UV;

layout(binding = 0) uniform sampler2D albedoTex;
layout(binding = 1) uniform sampler2D normalTex;
layout(binding = 2) uniform sampler2D metallicTex;
layout(binding = 3) uniform sampler2D roughnessTex;

layout (location = 0) out vec3 albedo;
layout (location = 1) out vec2 normal;
layout (location = 2) out float metallic;
layout (location = 3) out float roughness;

vec2 sign(vec2 v) {
    return vec2(
        v.x >= 0.0 ? 1.0 : -1.0,
        v.y >= 0.0 ? 1.0 : -1.0
    );
}

// TODO handle no normal map
vec2 encode(vec3 d) {
    vec2 e = d.xy / (abs(d.x) + abs(d.y) + abs(d.z));
    if (d.z < 0.0) e = (1.0 - abs(e.yx)) * sign(e);
    return e;
}

void main() {
    vec3 N = normalize(norm);
    vec3 T = normalize(tangent.xyz - dot(tangent.xyz, N) * N);
    vec3 B = cross(N, T) * tangent.w;

    mat3 TBN = mat3(T, B, N);

    albedo = texture(albedoTex, UV).rgb;
    normal = encode(normalize(TBN * (texture(normalTex, UV).rgb * 2.0 - 1.0)));
    metallic = texture(metallicTex, UV).r;
    roughness = texture(roughnessTex, UV).r;
}