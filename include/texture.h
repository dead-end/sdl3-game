#ifndef TEXTURE_H
#define TEXTURE_H

#include <SDL3/SDL.h>

#include "game_types.h"

SDL_AppResult texture_create_fill(SDL_Renderer *renderer, SDL_Texture **texture, const int w, const int h, const SDL_Color *color);

SDL_AppResult texture_render_camera(GameState *gs, SDL_Texture *texture);

#endif