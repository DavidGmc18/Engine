#version 460 core

struct light {
    vec4 pos;
    vec4 intensity;
};

layout(binding = 0) uniform sampler2DMS gAlbedo;
layout(binding = 1) uniform sampler2DMS gNormal;
layout(binding = 2) uniform sampler2DMS gMetallic;
layout(binding = 3) uniform sampler2DMS gRoughness;
layout(binding = 4) uniform sampler2DMS gDepth;
layout(std430, binding = 5) readonly buffer light_buffer { light lights[]; };

uniform mat4 invP;

layout(location = 0) out vec4 outColor;

const float PI = 3.14159265359;

vec2 sign(vec2 v) {
    return vec2(
        v.x >= 0.0 ? 1.0 : -1.0,
        v.y >= 0.0 ? 1.0 : -1.0
    );
}

vec3 decode(vec2 e) {
    vec3 d = vec3(e, 1.0 - abs(e.x) - abs(e.y));
    if (d.z < 0.0) d.xy = (1.0 - abs(d.yx)) * sign(d.xy);
    return normalize(d);
}

void main() {
    ivec2 pixel = ivec2(gl_FragCoord.xy);
    float depth = texelFetch(gDepth, pixel, gl_SampleID).r;
    if (depth == 0.0) discard;

    vec2 uv = (vec2(pixel) + gl_SamplePosition) / vec2(textureSize(gDepth));

    vec4 clip = vec4(uv * 2.0 - 1.0, depth, 1.0);
    vec4 view = invP * clip;
    vec3 pos = view.xyz / view.w;

    vec3 albedo = texelFetch(gAlbedo, pixel, gl_SampleID).rgb;
    vec3 N = decode(texelFetch(gNormal, pixel, gl_SampleID).rg);
    float metallic = texelFetch(gMetallic, pixel, gl_SampleID).r;
    float roughness = texelFetch(gRoughness, pixel, gl_SampleID).r;

    vec3 V = normalize(-pos);
    vec3 F0 = mix(vec3(0.04), albedo, metallic);

    float r = max(roughness, 0.045);
    float alpha = r * r;
    float alpha2 = alpha * alpha;
    float k = (alpha + 1.0) * (alpha + 1.0) / 8.0;
    float NdotV = max(dot(N, V), 0.0);

    vec3 color = vec3(0.0);

    // Lights
    for (int i = 0; i < lights.length(); ++i) {
        vec3 light_pos = lights[i].pos.xyz;
        vec3 intensity = lights[i].intensity.rgb;

        vec3 to_light = light_pos - pos;
        float light_distance2 = dot(to_light, to_light);
        if (light_distance2 <= 0.1) continue;
        vec3 radiance = intensity / (1.0 + light_distance2);

        vec3 L = normalize(to_light);
        vec3 H = normalize(V + L);
        vec3 F = F0 + (1.0 - F0) * pow(1.0 - clamp(dot(V, H), 0.0, 1.0), 5.0);
        float NdotL = max(dot(N, L), 0.0);
        if (NdotL <= 0.0) continue;

        // Diffuse
        vec3 kd = (1.0 - F) * (1.0 - metallic);
        vec3 diffuse = kd * albedo / PI;

        // Specular
        float NdotH = max(dot(N, H), 0.0);
        float denom = NdotH * NdotH * (alpha2 - 1.0) + 1.0;
        float D = alpha2 / (PI * denom * denom);

        float G = NdotV / (NdotV * (1.0 - k) + k) * NdotL / (NdotL * (1.0 - k) + k);

        vec3 specular = (D * G * F) / max(4.0 * NdotV * NdotL, 0.0001);

        color += (diffuse + specular) * radiance * NdotL;
    }

    outColor = vec4(color, 1.0);
}