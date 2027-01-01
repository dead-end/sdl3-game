#include "global.h"

/**
 * The function delegates the initialization to all globals.
 */
SDL_AppResult global_init(SDL_Renderer *renderer, Global *globals, const size_t num)
{
    SDL_AppResult result;
    for (size_t i = 0; i < num; i++)
    {
        result = globals[i].init(renderer);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }
    }
    return SDL_APP_CONTINUE;
}

/**
 * The function delegates the cleanup to all globals.
 */
void global_cleanup(Global *globals, const size_t num)
{
    for (size_t i = 0; i < num; i++)
    {
        globals[i].cleanup();
    }
}