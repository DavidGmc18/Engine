#pragma once

#include <SDL3/SDL.h>

struct SDL {
    SDL(SDL_InitFlags flags, int gl_major, int gl_minor);
    ~SDL();
};