#ifndef TURN_PHASE_H
#define TURN_PHASE_H

#include "game_types.h"

Drawable turn_phase_create();

Drawable tp_planning_create();

Drawable tp_moving_create();

Drawable tp_shooting_create();

Drawable mv_arrow_create();

SDL_AppResult tp_advance(GameState *gs);

#endif