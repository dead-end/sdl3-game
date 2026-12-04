#include "game_types.h"
#include "drawable.h"
#include "turn_phase.h"

//
// A drawable for each phase.
//
static Drawable *_turn_phases;

/**
 * TODO: not used, maybe not the correct place.
 */
void tp_advance(GameState *gs)
{
    gs->current_turn_phase = (gs->current_turn_phase + 1) % TURN_PHASE_COUNT;
}

/**
 * The init function allocates the drawables for the phases and initializes them.
 */
static SDL_AppResult _init(GameState *gs)
{
    //
    // Allocate the phases
    //
    _turn_phases = SDL_calloc(TURN_PHASE_COUNT, sizeof(Drawable));
    if (_turn_phases == NULL)
    {
        SDL_Log("Unable to allocate Drawables: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    /*
        for (int i = 0; i < TURN_PHASE_COUNT; i++)
        {
            _turn_phases[i] = SDL_calloc(1, sizeof(Drawable));
            if (_turn_phases[i] == NULL)
            {
                SDL_Log("Unable to allocate Drawable: %s", SDL_GetError());
                return SDL_APP_FAILURE;
            }
        }*/

    //
    // Create the phases
    //
    _turn_phases[0] = tp_planning_create();
    _turn_phases[1] = tp_moving_create();
    _turn_phases[2] = tp_shooting_create();

    //
    // Set the current phase
    //
    gs->current_turn_phase = TURN_PHASE_PLANNING;

    //
    // Call the init function on the phases.
    //
    SDL_AppResult result;
    for (int i = 0; i < TURN_PHASE_COUNT; i++)
    {
        if (_turn_phases[i].init)
        {
            result = _turn_phases[i].init(gs);
            if (result != SDL_APP_CONTINUE)
            {
                return result;
            }
        }
    }

    return SDL_APP_CONTINUE;
}

/**
 * The cleanup function calls the cleanup functions of the phases.
 */
static void _cleanup(GameState *gs)
{
    if (_turn_phases == NULL)
    {
        return;
    }

    for (int i = 0; i < TURN_PHASE_COUNT; i++)
    {
        if (_turn_phases[i].cleanup != NULL)
        {
            _turn_phases[i].cleanup(gs);
        }
    }

    SDL_free(_turn_phases);
    _turn_phases = NULL;
}

/**
 * The event function delegates the call to the current phase.
 */
static SDL_AppResult _event(GameState *gs, SDL_Event *event)
{
    if (_turn_phases[gs->current_turn_phase].event)
    {
        return _turn_phases[gs->current_turn_phase].event(gs, event);
    }
    return SDL_APP_CONTINUE;
}

/**
 * The update function delegates the call to the current phase.
 */
static SDL_AppResult _update(GameState *gs, const double delta_time)
{
    if (_turn_phases[gs->current_turn_phase].update)
    {
        return _turn_phases[gs->current_turn_phase].update(gs, delta_time);
    }
    return SDL_APP_CONTINUE;
}

/**
 * The render function delegates the call to the current phase.
 */
static SDL_AppResult _render(GameState *gs)
{
    if (_turn_phases[gs->current_turn_phase].render)
    {
        return _turn_phases[gs->current_turn_phase].render(gs);
    }
    return SDL_APP_CONTINUE;
}

/**
 * The function creates the Drawable.
 */
Drawable turn_phase_create()
{
    SDL_Log("Turn phase: create");

    Drawable d = {0};
    d.init = _init;
    d.event = _event;
    d.update = _update;
    d.render = _render;
    d.cleanup = _cleanup;
    return d;
}