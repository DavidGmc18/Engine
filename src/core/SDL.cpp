#include "SDL.hpp"
#include <cstdio>
#include <cstdlib>

SDL::SDL(SDL_InitFlags flags, int gl_major, int gl_minor) {
    if (!SDL_Init(flags)) {
        fprintf(stderr, "[SDL] failed init: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, gl_major);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, gl_minor);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
}

SDL::~SDL() {
    SDL_Quit();
}