#ifndef GLOBAL_H
#define GLOBAL_H

#include <SDL3/SDL.h>

typedef struct Global
{
    SDL_AppResult (*init)(SDL_Renderer *renderer);

    void (*cleanup)(void);
} Global;

SDL_AppResult global_init(SDL_Renderer *renderer, Global *globals, const size_t num);

void global_cleanup(Global *globals, const size_t num);

Global screen_manager_create(void);

Global button_create(void);

#endif