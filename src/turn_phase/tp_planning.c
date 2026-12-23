#include "game_state.h"
#include "drawable.h"
#include "ui.h"

static Drawable _ui_move;

static SDL_AppResult _init(GameState *gs)
{
    _ui_move = ui_move_create();

    if (_ui_move.init)
    {
        return _ui_move.init(gs);
    }

    return SDL_APP_CONTINUE;
}

static SDL_AppResult _event(GameState *gs, SDL_Event *event)
{
    if (_ui_move.event)
    {
        return _ui_move.event(gs, event);
    }

    return SDL_APP_CONTINUE;
}

static SDL_AppResult _update(GameState *gs, double delta_time)
{
    if (_ui_move.update)
    {
        return _ui_move.update(gs, delta_time);
    }

    return SDL_APP_CONTINUE;
}

static SDL_AppResult _render(GameState *gs)
{
    if (_ui_move.render)
    {
        return _ui_move.render(gs);
    }
    return SDL_APP_CONTINUE;
}

static void _cleanup(GameState *gs)
{
    if (_ui_move.cleanup)
    {
        _ui_move.cleanup(gs);
    }
    _ui_move = (Drawable){0};
}

/**
 * The function creates the Drawable.
 */
Drawable tp_planning_create()
{
    SDL_Log("Planning: create");

    Drawable d = {0};
    d.init = _init;
    d.event = _event;
    d.update = _update;
    d.render = _render;
    d.cleanup = _cleanup;
    return d;
}