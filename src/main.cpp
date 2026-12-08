#include "core/SDL.hpp"
#include "core/Window.hpp"
#include "input/Gamepad.hpp"
#include "render/Gbuffer.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>
#include <cstdio>
#include <glm/glm.hpp>
#include "render/LightBuffer.hpp"
#include "render/shader.hpp"
#include "render/Mesh.hpp"
#include "render/TextureCache.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <glm/matrix.hpp>
#include <vector>

glm::dmat4 view_matrix(glm::dvec3 pos, glm::dquat rot) {
    return glm::mat4_cast(glm::inverse(rot)) * glm::translate(glm::dmat4(1), -pos);
}

glm::dmat4 projection_mat(double fovy, double aspect, double near) {
    double f = 1.0 / std::tan(fovy * 0.5);
    glm::dmat4 P(0.0);
    P[0][0] = f / aspect;
    P[1][1] = f;
    P[2][3] = -1.0;
    P[3][2] = near;
    return P;
}

int main(int argc, char** argv) {
    SDL sdl(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD, 4, 6);

    Window window("Engine", 1280, 720);
    if (!window.make_current()) return -1;
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) return -1;

    if (!SDL_GL_SetSwapInterval(1)) {
        fprintf(stderr, "[SDL_GL] unable to set VSync: %s\n", SDL_GetError());
    }

    int w, h;
    SDL_GetWindowSizeInPixels(window, &w, &h);
    Gbuffer gbuffer(w, h, 4);

    GamepadManager gamepad_manager;

    GLuint geometry_vert = shader::compile("shader/geometry.vert", GL_VERTEX_SHADER);
    GLuint geometry_frag = shader::compile("shader/geometry.frag", GL_FRAGMENT_SHADER);
    GLuint lighting_vert = shader::compile("shader/lighting.vert", GL_VERTEX_SHADER);
    GLuint lighting_frag = shader::compile("shader/lighting.frag", GL_FRAGMENT_SHADER);

    GLuint geometry_program = shader::link({geometry_vert, geometry_frag});
    GLuint lighting_program = shader::link({lighting_vert, lighting_frag});

    glDeleteShader(geometry_vert);
    glDeleteShader(geometry_frag);
    glDeleteShader(lighting_vert);
    glDeleteShader(lighting_frag);

    GLint MV_loc = glGetUniformLocation(geometry_program, "MV");
    GLint MVP_loc = glGetUniformLocation(geometry_program, "MVP");
    GLint NM_loc = glGetUniformLocation(geometry_program, "NM");
    GLint invP_loc = glGetUniformLocation(lighting_program, "invP");





    std::initializer_list<Vertex> vertices = {
        {{-0.5f, -0.5f, 0.0f}, {0, 0, 1}, {1, 0, 0, 1}, {-0.5, -0.5}},
        {{ 0.5f, -0.5f, 0.0f}, {0, 0, 1}, {1, 0, 0, 1}, { 0.5, -0.5}},
        {{ 0.5f,  0.5f, 0.0f}, {0, 0, 1}, {1, 0, 0, 1}, { 0.5,  0.5}},
        {{-0.5f,  0.5f, 0.0f}, {0, 0, 1}, {1, 0, 0, 1}, {-0.5,  0.5}}
    };

    std::initializer_list<u32> indices = {
        0, 1, 2,
        2, 3, 0
    };

    TextureCache tex;
    Mesh mesh(
        vertices, indices, 
        tex.get("assets/brickwall.albedo.jpg"),
        tex.get("assets/brickwall.normal.jpg"),
        tex.get(0.0),
        tex.get(0.6)
    );





    GLuint DVAO;
    glCreateVertexArrays(1, &DVAO);





    glm::dmat4 M = glm::dmat4(1.0);
    glm::dmat4 P = projection_mat(glm::radians(90.0), (double)w/h, 0.001);





    std::vector<Light> lights {
        Light(glm::vec3(0, 0, 0.5), glm::vec3(3))
    };
    LightBuffer light_buffer;





    glm::dvec3 pos(glm::dvec3(0, 0, 1));
    glm::dquat rot(1.0, 0.0, 0.0, 0.0);





    uint64_t prev_frame = SDL_GetTicksNS();

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT: 
                    running = false;
                    break;

                case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
                    if (!event.window.data1 || !event.window.data2) break;
                    w = event.window.data1;
                    h = event.window.data2;
                    gbuffer.resize(w, h);
                    P = projection_mat(glm::radians(90.0), (double)w/h, 0.001);
                    break;

                case SDL_EVENT_KEY_DOWN:
                    switch (event.key.key) {
                        case SDLK_F11: {
                            SDL_WindowFlags flags = SDL_GetWindowFlags(window);
                            SDL_SetWindowFullscreen(window, !(flags & SDL_WINDOW_FULLSCREEN));
                            break;
                        }
                    } 
                    break;

                case SDL_EVENT_GAMEPAD_ADDED:
                case SDL_EVENT_GAMEPAD_REMOVED:
                    gamepad_manager.handle_event(event);
                    break;
            }
        }

        uint64_t now = SDL_GetTicksNS();
        double dt = double(now - prev_frame) / 1e9;
        prev_frame = now;

        if (const Gamepad* gamepad = gamepad_manager.get_active()) {
            pos.x += dt * gamepad->get_axis(SDL_GAMEPAD_AXIS_LEFTX);
            pos.z += dt * gamepad->get_axis(SDL_GAMEPAD_AXIS_LEFTY);
            pos.y += dt * (gamepad->get_axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) - gamepad->get_axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER));

            glm::dquat yaw_rot = glm::angleAxis(dt * -gamepad->get_axis(SDL_GAMEPAD_AXIS_RIGHTX), glm::dvec3(0.0, 1.0, 0.0));
            glm::dquat pitch_rot = glm::angleAxis(dt * -gamepad->get_axis(SDL_GAMEPAD_AXIS_RIGHTY), glm::dvec3(1.0, 0.0, 0.0));
            rot = glm::normalize(yaw_rot * rot * pitch_rot);
        }


        glm::dmat4 V = view_matrix(glm::dvec3(pos), rot);

        glm::dmat4 MV = V * M;
        glm::dmat4 MVP = P * MV;
        glm::dmat3 NM = glm::transpose(glm::inverse(glm::dmat3(MV)));
        glm::dmat4 invP = glm::inverse(P);

        light_buffer.update(lights, V);

        // Geometry pass
        gbuffer.bind();
        glClear(GL_DEPTH_BUFFER_BIT);

        glUseProgram(geometry_program);
        glProgramUniformMatrix4fv(geometry_program, MV_loc, 1, GL_FALSE, glm::value_ptr(glm::mat4(MV)));
        glProgramUniformMatrix4fv(geometry_program, MVP_loc, 1, GL_FALSE, glm::value_ptr(glm::mat4(MVP)));
        glProgramUniformMatrix3fv(geometry_program, NM_loc, 1, GL_FALSE, glm::value_ptr(glm::mat3(NM)));

        mesh.draw();

        // Lighting pass
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, w, h);

        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);

        gbuffer.bind_textures();
        light_buffer.bind(5);
        glClearColor(0.0, 0.0, 0.0, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(lighting_program);
        glProgramUniformMatrix4fv(lighting_program, invP_loc, 1, GL_FALSE, glm::value_ptr(glm::mat4(invP)));

        glBindVertexArray(DVAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        SDL_GL_SwapWindow(window);
    }

    return 0;
}