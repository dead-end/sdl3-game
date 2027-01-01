#include <SDL3/SDL.h>

#include "screen.h"
#include "screen_manager.h"
#include "global.h"

/**
 * The struct for the ScreenManager is private.
 */
typedef struct ScreenManager
{
    int current;
    bool change;
    int next;
    Screen screens[SCREEN_COUNT];
} ScreenManager;

static ScreenManager *sm = NULL;

/**
 * The function to register new Screens
 */
static void _register_screen(ScreenType type, Screen screen)
{
    SDL_assert(type < SCREEN_COUNT);

    sm->screens[type] = screen;
}

/**
 * The function registers a request for a screen change. The change is not done
 * immediately. It will be processed at the beginning of the next frame, to
 * prevent errors.
 */
void sm_change_screen(ScreenType next)
{
    SDL_assert(next < SCREEN_COUNT);

    sm->next = next;
    sm->change = true;
}

/**
 * The function processes the change of the screen.
 */
SDL_AppResult sm_process_change(SDL_Renderer *renderer)
{
    Screen *current;

    //
    // Check if a change of the screen is requested
    //
    if (!sm->change)
    {
        return SDL_APP_CONTINUE;
    }

    //
    // Cleanup the old screen
    //
    current = &(sm->screens[sm->current]);
    if (current->cleanup)
    {
        current->cleanup();
    }

    //
    // Change the screen
    //
    sm->current = sm->next;
    sm->change = false;

    //
    // Initialize the new screen
    //
    current = &(sm->screens[sm->current]);
    if (current->init)
    {
        return current->init(renderer);
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function calls the event function of the screen.
 */
SDL_AppResult sm_screen_event(SDL_Event *event)
{
    Screen *current = &(sm->screens[sm->current]);
    if (current->event)
    {
        return current->event(event);
    }
    return SDL_APP_CONTINUE;
}

/**
 * The function calls the update function of the screen.
 */
SDL_AppResult sm_screen_update(double delta_time)
{
    Screen *current = &(sm->screens[sm->current]);
    if (current->update)
    {
        return current->update(delta_time);
    }
    return SDL_APP_CONTINUE;
}

/**
 * The function calls the render function of the screen.
 */
SDL_AppResult sm_screen_render()
{
    Screen *current = &(sm->screens[sm->current]);
    if (current->render)
    {
        return current->render();
    }
    return SDL_APP_CONTINUE;
}

/**
 * The function initializes the ScreenManager.
 */
static SDL_AppResult _init(SDL_Renderer *renderer)
{
    //
    // Allocate memory
    //
    sm = SDL_calloc(1, sizeof(ScreenManager));
    if (!sm)
    {
        SDL_Log("Unable to allocate ScreenManager");
        return SDL_APP_FAILURE;
    }

    //
    // Register screens
    //
    _register_screen(SCREEN_START, ScreenStart_Create());
    _register_screen(SCREEN_GAME, ScreenGame_Create());

    //
    // Setup the initial screen
    //
    sm_change_screen(SCREEN_START);
    return sm_process_change(renderer);
}

/**
 * The function calls the cleanup function of the screen.
 */
static void _cleanup(void)
{
    if (!sm)
    {
        return;
    }

    //
    // Call the cleanup function of the current screen
    //
    Screen *current = &(sm->screens[sm->current]);
    if (current->cleanup)
    {
        current->cleanup();
    }

    SDL_free(sm);
    sm = NULL;
}

Global screen_manager_create(void)
{
    SDL_Log("Screen manager: create");

    Global s = {0};
    s.init = _init;
    s.cleanup = _cleanup;
    return s;
}