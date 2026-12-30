#ifndef BLEND_MODE_H
#define BLEND_MODE_H

#include "game_types.h"

typedef struct BlendModes
{
    SDL_BlendMode old;
    const SDL_BlendMode new;
} BlendModes;

SDL_AppResult blend_mode_set(GameState *gs, BlendModes *modes);

SDL_AppResult blend_mode_reset(GameState *gs, BlendModes *modes);

#endif