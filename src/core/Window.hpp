#pragma once

#include <SDL3/SDL.h>

class Window {
    SDL_Window* handle = nullptr;
    SDL_GLContext context = nullptr;
public:
    Window(const char* title, int w, int h);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    operator SDL_Window*() const;

    bool make_current();
};