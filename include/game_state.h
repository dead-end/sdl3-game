#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "game_types.h"

SDL_AppResult gs_setup(GameState *gs, SDL_Renderer *renderer);

void gs_frect_to_camera(const GameState *gs, SDL_FRect *r);

#define gs_current_starship(gs) (&(gs)->starships[(gs)->current_starship])

#endif