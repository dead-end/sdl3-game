#ifndef DRAWABLE_H
#define DRAWABLE_H

#include "game_types.h"

Drawable Camera_Create();

Drawable background_create();

Drawable Stars_Create();

Drawable hexagons_create();

Drawable Spaceship_Create();

Drawable Highlight_Create();

Drawable ui_background_create();

SDL_AppResult drawable_init(GameState *gs, const Drawable drawables[], const size_t num);

SDL_AppResult drawable_enter(GameState *gs, const Drawable drawables[], const size_t num);

SDL_AppResult drawable_event(GameState *gs, const Drawable drawables[], const size_t num, SDL_Event *event);

SDL_AppResult drawable_update(GameState *gs, const Drawable drawables[], const size_t num, double delta_time);

SDL_AppResult drawable_render(GameState *gs, const Drawable drawables[], const size_t num);

void drawable_cleanup(GameState *gs, const Drawable drawables[], const size_t num);

#endif