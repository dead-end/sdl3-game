#include "game_types.h"
#include "drawable.h"
#include "turn_phase.h"

//
// A drawable for each phase.
//
static Drawable *_turn_phases;

bool _advance = false;

/**
 * The function registers a request for an advance.
 */
SDL_AppResult tp_request_advance()
{
    _advance = true;

    return SDL_APP_CONTINUE;
}

/**
 * The function advances to the next phase.
 */
SDL_AppResult _do_advance(GameState *gs)
{
    //
    // Change the phase and if necessary the starship.
    //
    gs->current_turn_phase = (gs->current_turn_phase + 1) % TURN_PHASE_COUNT;
    if (gs->current_turn_phase == 0)
    {
        gs->current_starship = (gs->current_starship + 1) % gs->num_starships;
    }
    SDL_Log("advance - current: %zu phase: %d", gs->current_starship, gs->current_turn_phase);

    //
    // Call the enter function for the next phase.
    //
    const Drawable phase = _turn_phases[gs->current_turn_phase];
    if (phase.enter)
    {
        return phase.enter(gs);
    }

    return SDL_APP_CONTINUE;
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
    return drawable_init(gs, _turn_phases, TURN_PHASE_COUNT);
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

    drawable_cleanup(gs, _turn_phases, TURN_PHASE_COUNT);

    SDL_free(_turn_phases);
    _turn_phases = NULL;
}

/**
 * The event function delegates the call to the current phase.
 */
static SDL_AppResult _event(GameState *gs, SDL_Event *event)
{
    const Drawable phase = _turn_phases[gs->current_turn_phase];
    if (phase.event)
    {
        return phase.event(gs, event);
    }
    return SDL_APP_CONTINUE;
}

/**
 * The update function delegates the call to the current phase.
 */
static SDL_AppResult _update(GameState *gs, const double delta_time)
{
    //
    // Before we start with the update, we check if we have a request for an
    // advance.
    //
    if (_advance)
    {
        SDL_AppResult result = _do_advance(gs);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }
        _advance = false;
    }

    const Drawable phase = _turn_phases[gs->current_turn_phase];
    if (phase.update)
    {
        return phase.update(gs, delta_time);
    }
    return SDL_APP_CONTINUE;
}

/**
 * The render function delegates the call to the current phase.
 */
static SDL_AppResult _render(GameState *gs)
{
    const Drawable phase = _turn_phases[gs->current_turn_phase];
    if (phase.render)
    {
        return phase.render(gs);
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