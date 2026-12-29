#include "drawable.h"

/**
 * Delegate the init call
 */
SDL_AppResult drawable_init(GameState *gs, const Drawable drawables[], const size_t num)
{
    SDL_AppResult result;

    for (size_t i = 0; i < num; i++)
    {
        if (drawables[i].init)
        {
            result = drawables[i].init(gs);
            if (result != SDL_APP_CONTINUE)
            {
                return result;
            }
        }
    }
    return SDL_APP_CONTINUE;
}

/**
 * Delegate the enter call
 */
SDL_AppResult drawable_enter(GameState *gs, const Drawable drawables[], const size_t num)
{
    SDL_AppResult result;

    for (size_t i = 0; i < num; i++)
    {
        if (drawables[i].enter)
        {
            result = drawables[i].enter(gs);
            if (result != SDL_APP_CONTINUE)
            {
                return result;
            }
        }
    }
    return SDL_APP_CONTINUE;
}

/**
 * Delegate the event call
 */
SDL_AppResult drawable_event(GameState *gs, const Drawable drawables[], const size_t num, SDL_Event *event)
{
    SDL_AppResult result;

    for (size_t i = 0; i < num; i++)
    {
        if (drawables[i].event)
        {
            result = drawables[i].event(gs, event);
            if (result != SDL_APP_CONTINUE)
            {
                return result;
            }
        }
    }
    return SDL_APP_CONTINUE;
}

/**
 * Delegate the update call
 */
SDL_AppResult drawable_update(GameState *gs, const Drawable drawables[], const size_t num, double delta_time)
{
    SDL_AppResult result;

    for (size_t i = 0; i < num; i++)
    {
        if (drawables[i].update)
        {
            result = drawables[i].update(gs, delta_time);
            if (result != SDL_APP_CONTINUE)
            {
                return result;
            }
        }
    }
    return SDL_APP_CONTINUE;
}

/**
 * Delegate the render call
 */
SDL_AppResult drawable_render(GameState *gs, const Drawable drawables[], const size_t num)
{
    SDL_AppResult result;

    for (size_t i = 0; i < num; i++)
    {
        if (drawables[i].render)
        {
            result = drawables[i].render(gs);
            if (result != SDL_APP_CONTINUE)
            {
                return result;
            }
        }
    }
    return SDL_APP_CONTINUE;
}

/**
 * Delegate the cleanup call
 */
void drawable_cleanup(GameState *gs, const Drawable drawables[], const size_t num)
{
    for (size_t i = 0; i < num; i++)
    {
        if (drawables[i].cleanup)
        {
            drawables[i].cleanup(gs);
        }
    }
}