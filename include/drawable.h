#ifndef DRAWABLE_H
#define DRAWABLE_H

#include "game_types.h"

Drawable Camera_Create();

Drawable Background_Create();

Drawable Stars_Create();

Drawable Hexagons_Create();

Drawable Spaceship_Create();

Drawable Highlight_Create();

Drawable Ui_Create();

SDL_AppResult drawable_init(GameState *gs, const Drawable drawables[], const int num);

SDL_AppResult drawable_event(GameState *gs, const Drawable drawables[], const int num, SDL_Event *event);

SDL_AppResult drawable_update(GameState *gs, const Drawable drawables[], const int num, double delta_time);

SDL_AppResult drawable_render(GameState *gs, const Drawable drawables[], const int num);

void drawable_cleanup(GameState *gs, const Drawable drawables[], const int num);

#endif