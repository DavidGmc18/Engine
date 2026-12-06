#include "TextureCache.hpp"
#include <cmath>
#include <filesystem>

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

TextureCache::~TextureCache() {
    for (auto& [path, tex] : map) glDeleteTextures(1, &tex);
}

GLuint TextureCache::get(const std::string& path) {
    std::string key = std::filesystem::weakly_canonical(path).string();

    auto it = map.find(key);
    if (it != map.end()) return it->second;

    int w, h, c;
    unsigned char* data = stbi_load(key.c_str(), &w, &h, &c, 0);
    if (!data) {
        fprintf(stderr, "[Texture] Failed to load '%s': %s\n", key.c_str(), stbi_failure_reason());
        return 0;
    }

    if (!c || c > 4) {
        stbi_image_free(data);
        fprintf(stderr, "[Texture] Failed to load '%s': %d channels returned\n", key.c_str(), c);
        return 0;
    }

    struct { GLenum external, internal; } formats[] = {
        {GL_RED, GL_R8},
        {GL_RG, GL_RG8},
        {GL_RGB, GL_RGB8},
        {GL_RGBA, GL_RGBA8},
    };

    int levels = std::floor(std::log2(std::max(w, h))) + 1;

    GLuint tex;
    glCreateTextures(GL_TEXTURE_2D, 1, &tex);
    glTextureStorage2D(tex, levels, formats[c-1].internal, w, h);
    glTextureSubImage2D(tex, 0, 0, 0, w, h, formats[c-1].external, GL_UNSIGNED_BYTE, data);
    glGenerateTextureMipmap(tex);
    glTextureParameteri(tex, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTextureParameteri(tex, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);

    map.try_emplace(key, tex);
    return tex;
}