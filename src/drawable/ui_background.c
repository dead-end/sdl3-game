#include "game_state.h"

/**
 * The function initializes the background for the ui.
 */
static SDL_AppResult _init(GameState *gs)
{
    int w, h;

    //
    // Get the size of the screen
    //
    if (!SDL_GetRenderOutputSize(gs->renderer, &w, &h))
    {
        SDL_Log("SDL_GetRenderOutputSize: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    gs->ui.x = gs->camera.w;
    gs->ui.y = 0;
    gs->ui.w = w - gs->camera.w;
    gs->ui.h = h;

    return SDL_APP_CONTINUE;
}

/**
 * The function renders the background of the ui.
 */
static SDL_AppResult _render(GameState *gs)
{

    if (!SDL_SetRenderDrawColor(gs->renderer, 135, 175, 205, 255))
    {
        SDL_Log("SDL_SetRenderDrawColor: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_RenderFillRect(gs->renderer, &gs->ui))
    {
        SDL_Log("SDL_RenderFillRect: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function creates the Drawable.
 */
Drawable ui_background_create()
{
    SDL_Log("ui background: create");

    Drawable d = {0};
    d.init = _init;
    d.event = NULL;
    d.update = NULL;
    d.render = _render;
    d.cleanup = NULL;
    return d;
}