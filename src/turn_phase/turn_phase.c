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
    return drawable_event(gs, _turn_phases, TURN_PHASE_COUNT, event);
}

/**
 * The update function delegates the call to the current phase.
 */
static SDL_AppResult _update(GameState *gs, const double delta_time)
{
    return drawable_update(gs, _turn_phases, TURN_PHASE_COUNT, delta_time);
}

/**
 * The render function delegates the call to the current phase.
 */
static SDL_AppResult _render(GameState *gs)
{
    return drawable_render(gs, _turn_phases, TURN_PHASE_COUNT);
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