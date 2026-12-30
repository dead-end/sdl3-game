#include "game_types.h"
#include "blend_mode.h"

/**
 * The function sets the blend mode if necessary.
 */
SDL_AppResult blend_mode_set(GameState *gs, BlendModes *modes)
{
    //
    // Read the current blend mode.
    //
    if (!SDL_GetRenderDrawBlendMode(gs->renderer, &modes->old))
    {
        SDL_Log("SDL_GetRenderDrawBlendMode: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (modes->old != modes->new)
    {
        //
        // Set the new blend mode
        //
        if (!SDL_SetRenderDrawBlendMode(gs->renderer, modes->new))
        {
            SDL_Log("SDL_SetRenderDrawBlendMode: %s", SDL_GetError());
            return SDL_APP_FAILURE;
        }
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function resets the blend mode if the old and new value differ.
 */
SDL_AppResult blend_mode_reset(GameState *gs, BlendModes *modes)
{
    if (modes->old != modes->new)
    {
        if (!SDL_SetRenderDrawBlendMode(gs->renderer, modes->old))
        {
            SDL_Log("SDL_SetRenderDrawBlendMode: %s", SDL_GetError());
            return SDL_APP_FAILURE;
        }
    }

    return SDL_APP_CONTINUE;
}