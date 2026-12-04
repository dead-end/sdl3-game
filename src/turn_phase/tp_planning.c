

#include "game_state.h"
#include "drawable.h"

static SDL_AppResult _event(GameState *gs, SDL_Event *event)
{
    (void)gs;
    (void)event;

    SDL_Log("planning");
    return SDL_APP_CONTINUE;
}

/**
 * The function creates the Drawable.
 */
Drawable tp_planning_create()
{
    SDL_Log("Planning: create");

    Drawable d = {0};
    d.init = NULL;
    d.event = _event;
    d.update = NULL;
    d.render = NULL;
    d.cleanup = NULL;
    return d;
}