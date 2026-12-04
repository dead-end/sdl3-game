#include "game_state.h"
#include "drawable.h"

/**
 * The function creates the Drawable.
 */
Drawable tp_shooting_create()
{
    SDL_Log("Shooting: create");

    Drawable d = {0};
    d.init = NULL;
    d.event = NULL;
    d.update = NULL;
    d.render = NULL;
    d.cleanup = NULL;
    return d;
}