#include "game_state.h"
#include "drawable.h"
#include "turn_phase.h"

static SDL_AppResult _update(GameState *gs, double delta_time)
{
    (void)gs;
    (void)delta_time;

    return tp_request_advance();
}

/**
 * The function creates the Drawable.
 */
Drawable tp_shooting_create()
{
    SDL_Log("Shooting: create");

    Drawable d = {0};
    d.init = NULL;
    d.event = NULL;
    d.update = _update;
    d.render = NULL;
    d.cleanup = NULL;
    return d;
}