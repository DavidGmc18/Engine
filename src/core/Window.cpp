#include "Window.hpp"
#include <SDL3/SDL_video.h>
#include <cstdio>
#include <cstdlib>

Window::Window(const char* title, int w, int h) {
    handle = SDL_CreateWindow(title, w, h, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!handle) {
        fprintf(stderr, "[SDL] window creation failed: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    context = SDL_GL_CreateContext(handle);
    if (!context) {
        fprintf(stderr, "[SDL_GL] openGL context creation failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(handle);
        exit(EXIT_FAILURE);
    }
}

Window::~Window() {
    if (context) SDL_GL_DestroyContext(context);
    if (handle) SDL_DestroyWindow(handle);
}

Window::operator SDL_Window*() const {
    return handle;
}

bool Window::make_current() {
    return SDL_GL_MakeCurrent(handle, context);
}