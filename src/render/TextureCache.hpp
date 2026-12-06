#pragma once

#include <glad/glad.h>
#include <string>
#include <unordered_map>

class TextureCache {
    std::unordered_map<std::string, GLuint> map;

public:
    TextureCache() = default;
    ~TextureCache();

    TextureCache(const TextureCache&) = delete;
    TextureCache& operator=(const TextureCache&) = delete;

    TextureCache(TextureCache&& other) = delete;
    TextureCache& operator=(TextureCache&& other) = delete;

    GLuint get(const std::string& path);
};