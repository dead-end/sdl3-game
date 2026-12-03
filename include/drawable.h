#ifndef DRAWABLE_H
#define DRAWABLE_H

#include <SDL3/SDL.h>

#include "game_state.h"

typedef struct Drawable
{
    SDL_AppResult (*init)(GameState *gs);

    SDL_AppResult (*event)(GameState *gs, SDL_Event *event);

    SDL_AppResult (*update)(GameState *gs, double delta_time);

    SDL_AppResult (*render)(GameState *gs);

    void (*cleanup)();
} Drawable;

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

void drawable_cleanup(const Drawable drawables[], const int num);

#endif