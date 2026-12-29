#include "game_state.h"
#include "turn_phase.h"
#include "ui.h"

#define NUM_DRAWABLES 2

Drawable _drawables[NUM_DRAWABLES];

static SDL_AppResult _init(GameState *gs)
{
    _drawables[0] = ui_move_create();
    _drawables[1] = mv_arrow_create();

    return drawable_init(gs, _drawables, NUM_DRAWABLES);
}

static SDL_AppResult _enter(GameState *gs)
{
    return drawable_enter(gs, _drawables, NUM_DRAWABLES);
}

static SDL_AppResult _event(GameState *gs, SDL_Event *event)
{
    return drawable_event(gs, _drawables, NUM_DRAWABLES, event);
}

static SDL_AppResult _update(GameState *gs, double delta_time)
{
    return drawable_update(gs, _drawables, NUM_DRAWABLES, delta_time);
}

static SDL_AppResult _render(GameState *gs)
{
    return drawable_render(gs, _drawables, NUM_DRAWABLES);
}

static void _cleanup(GameState *gs)
{
    return drawable_cleanup(gs, _drawables, NUM_DRAWABLES);
}

/**
 * The function creates the Drawable.
 */
Drawable tp_planning_create()
{
    SDL_Log("Planning: create");

    Drawable d = {0};
    d.init = _init;
    d.enter = _enter;
    d.event = _event;
    d.update = _update;
    d.render = _render;
    d.cleanup = _cleanup;
    return d;
}