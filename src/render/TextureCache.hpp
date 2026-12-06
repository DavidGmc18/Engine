#pragma once

#include <glad/glad.h>
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

class TextureCache {
    std::unordered_map<std::string, GLuint> map;

    GLuint create(const std::string& key, int w, int h, int c, unsigned char* data);

public:
    TextureCache() = default;
    ~TextureCache();

    TextureCache(const TextureCache&) = delete;
    TextureCache& operator=(const TextureCache&) = delete;

    TextureCache(TextureCache&& other) = delete;
    TextureCache& operator=(TextureCache&& other) = delete;

    GLuint get(const std::string& path);
    GLuint get(const glm::vec3& color);
    GLuint get(float value);
};