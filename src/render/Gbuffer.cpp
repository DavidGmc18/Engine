#include "Gbuffer.hpp"
#include <cstdio>

void Gbuffer::create_buffers() {
    // ALBEDO
    glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 1, &albedo);
    glTextureStorage2DMultisample(albedo, s, GL_RGB8, w, h, GL_TRUE);
    glNamedFramebufferTexture(FBO, GL_COLOR_ATTACHMENT0, albedo, 0);

    // NORMAL
    glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 1, &normal);
    glTextureStorage2DMultisample(normal, s, GL_RGB16F, w, h, GL_TRUE); // TODO can be reduced to just VEC2
    glNamedFramebufferTexture(FBO, GL_COLOR_ATTACHMENT1, normal, 0);

    // METALLIC
    glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 1, &metallic);
    glTextureStorage2DMultisample(metallic, s, GL_R8, w, h, GL_TRUE);
    glNamedFramebufferTexture(FBO, GL_COLOR_ATTACHMENT2, metallic, 0);

    // ROUGHNESS
    glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 1, &roughness);
    glTextureStorage2DMultisample(roughness, s, GL_R8, w, h, GL_TRUE);
    glNamedFramebufferTexture(FBO, GL_COLOR_ATTACHMENT3, roughness, 0);

    // DEPTH
    glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 1, &depth);
    glTextureStorage2DMultisample(depth, s, GL_DEPTH_COMPONENT32F, w, h, GL_TRUE);
    glNamedFramebufferTexture(FBO, GL_DEPTH_ATTACHMENT, depth, 0);
}

void Gbuffer::destroy_buffers() {
    if (albedo) { glDeleteTextures(1, &albedo); albedo = 0; }
    if (normal) { glDeleteTextures(1, &normal); normal = 0; }
    if (metallic) { glDeleteTextures(1, &metallic); metallic = 0; }
    if (roughness) { glDeleteTextures(1, &roughness); roughness = 0; }
    if (depth) { glDeleteTextures(1, &depth); depth = 0; }
}

Gbuffer::Gbuffer(int w, int h, int s): w(w), h(h), s(s) {
    glCreateFramebuffers(1, &FBO);

    create_buffers();

    GLenum buffers[] = {
        GL_COLOR_ATTACHMENT0,
        GL_COLOR_ATTACHMENT1,
        GL_COLOR_ATTACHMENT2,
        GL_COLOR_ATTACHMENT3,
    };
    glNamedFramebufferDrawBuffers(FBO, sizeof(buffers)/sizeof(*buffers), buffers);

    if (glCheckNamedFramebufferStatus(FBO, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "[GL] Multisampled Gbuffer is incomplete!\n");
    }
}

Gbuffer::~Gbuffer() {
    destroy_buffers();
    if (FBO) glDeleteFramebuffers(1, &FBO);
}

void Gbuffer::resize(int w, int h, int s) {
    this->w = w;
    this->h = h;
    if (s) this->s = s;
    destroy_buffers();
    create_buffers();
    if (glCheckNamedFramebufferStatus(FBO, GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "[GL] Multisampled Gbuffer is incomplete!\n");
    }
}

void Gbuffer::bind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);
    glViewport(0, 0, w, h);

    glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);
    glDepthFunc(GL_GREATER);
    glClearDepth(0.0);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
}

void Gbuffer::bind_textures() const {
    glBindTextureUnit(0, albedo);
    glBindTextureUnit(1, normal);
    glBindTextureUnit(2, metallic);
    glBindTextureUnit(3, roughness);
    glBindTextureUnit(4, depth);
}