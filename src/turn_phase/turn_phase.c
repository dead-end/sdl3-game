#include "game_types.h"
#include "drawable.h"
#include "turn_phase.h"

//
// The structure is needed to be able to use the drawable_XXX functions.
//
typedef struct TP_Drawables
{
    Drawable *drawables;
    size_t num;
} TP_Drawables;

//
// A drawable for each phase.
//
static TP_Drawables *_tp_drawables = NULL;

//
// Used to store the request for advance. We want to advance at the beginning
// of the update.
//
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
    const TP_Drawables tp_drawables = _tp_drawables[gs->current_turn_phase];
    return drawable_enter(gs, tp_drawables.drawables, tp_drawables.num);
}

/**
 * Call the init functions of the drawables.
 */
static SDL_AppResult _call_init(GameState *gs, TP_Drawables *tp_drawables)
{
    SDL_AppResult result;

    for (size_t i = 0; i < TURN_PHASE_COUNT; i++)
    {
        result = drawable_init(gs, tp_drawables[i].drawables, tp_drawables[i].num);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }
    }
    return SDL_APP_CONTINUE;
}

/**
 * The function initializes the planning phase
 */
static SDL_AppResult _init_planning(TP_Drawables *tp_drawables)
{
    tp_drawables->num = 2;
    tp_drawables->drawables = SDL_calloc(tp_drawables->num, sizeof(Drawable));
    if (!tp_drawables->drawables)
    {
        SDL_Log("SDL_calloc failed!");
        return SDL_APP_FAILURE;
    }

    tp_drawables->drawables[0] = ui_move_create();
    tp_drawables->drawables[1] = mv_arrow_create();

    return SDL_APP_CONTINUE;
}

/**
 * The function initializes the move phase
 */
static SDL_AppResult _init_moving(TP_Drawables *tp_drawables)
{
    tp_drawables->num = 1;
    tp_drawables->drawables = SDL_calloc(tp_drawables->num, sizeof(Drawable));
    if (!tp_drawables->drawables)
    {
        SDL_Log("SDL_calloc failed!");
        return SDL_APP_FAILURE;
    }

    tp_drawables->drawables[0] = tp_moving_create();

    return SDL_APP_CONTINUE;
}

/**
 * The function initializes the shooting phase
 */
static SDL_AppResult _init_targeting(TP_Drawables *tp_drawables)
{
    tp_drawables->num = 1;
    tp_drawables->drawables = SDL_calloc(tp_drawables->num, sizeof(Drawable));
    if (!tp_drawables->drawables)
    {
        SDL_Log("SDL_calloc failed!");
        return SDL_APP_FAILURE;
    }

    tp_drawables->drawables[0] = ui_targeting_create();

    return SDL_APP_CONTINUE;
}

/**
 * The function initializes the shooting phase
 */
static SDL_AppResult _init_shooting(TP_Drawables *tp_drawables)
{
    tp_drawables->num = 1;
    tp_drawables->drawables = SDL_calloc(tp_drawables->num, sizeof(Drawable));
    if (!tp_drawables->drawables)
    {
        SDL_Log("SDL_calloc failed!");
        return SDL_APP_FAILURE;
    }

    tp_drawables->drawables[0] = tp_shooting_create();

    return SDL_APP_CONTINUE;
}

/**
 * The init function allocates the drawables for the phases and initializes them.
 */
static SDL_AppResult _init(GameState *gs)
{
    SDL_AppResult result;

    _tp_drawables = SDL_calloc(TURN_PHASE_COUNT, sizeof(TP_Drawables));
    if (!_tp_drawables)
    {
        SDL_Log("SDL_calloc failed!");
        return SDL_APP_FAILURE;
    }

    //
    // Planning
    //
    result = _init_planning(&_tp_drawables[TURN_PHASE_PLANNING]);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    //
    // Moving
    //
    result = _init_moving(&_tp_drawables[TURN_PHASE_MOVING]);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    //
    // TARGETING
    //
    result = _init_targeting(&_tp_drawables[TURN_PHASE_TARGETING]);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    //
    // Shooting
    //
    result = _init_shooting(&_tp_drawables[TURN_PHASE_SHOOTING]);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    //
    // Set the current phase
    //
    gs->current_turn_phase = TURN_PHASE_PLANNING;

    return _call_init(gs, _tp_drawables);
}

/**
 * The cleanup function calls the cleanup functions of the phases.
 */
static void _cleanup(GameState *gs)
{
    if (_tp_drawables)
    {
        for (size_t i = 0; i < TURN_PHASE_COUNT; i++)
        {
            //
            // Cleanup the drawables of each turn phase
            //
            if (_tp_drawables[i].drawables)
            {
                drawable_cleanup(gs, _tp_drawables[i].drawables, _tp_drawables[i].num);

                SDL_free(_tp_drawables[i].drawables);

                _tp_drawables[i].drawables = NULL;
                _tp_drawables[i].num = 0;
            }
        }

        //
        // Free the array
        //
        SDL_free(_tp_drawables);
        _tp_drawables = NULL;
    }
}

/**
 * The event function delegates the call to the current phase.
 */
static SDL_AppResult _event(GameState *gs, SDL_Event *event)
{
    const TP_Drawables tp_drawables = _tp_drawables[gs->current_turn_phase];
    return drawable_event(gs, tp_drawables.drawables, tp_drawables.num, event);
}

/**
 * The update function delegates the call to the drawables of the current
 * phase.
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

    const TP_Drawables tp_drawables = _tp_drawables[gs->current_turn_phase];
    return drawable_update(gs, tp_drawables.drawables, tp_drawables.num, delta_time);
}

/**
 * The render function delegates the call to the drawables of the current
 * phase.
 */
static SDL_AppResult _render(GameState *gs)
{
    const TP_Drawables tp_drawables = _tp_drawables[gs->current_turn_phase];
    return drawable_render(gs, tp_drawables.drawables, tp_drawables.num);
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