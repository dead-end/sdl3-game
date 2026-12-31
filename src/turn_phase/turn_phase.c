#include "game_types.h"
#include "drawable.h"
#include "turn_phase.h"
#include "ui.h"

typedef struct TP_Drawables
{
    Drawable *drawables;
    size_t num;
} TP_Drawables;

//
// A drawable for each phase.
//
static TP_Drawables *_tp_drawables = NULL;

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
 * The init function allocates the drawables for the phases and initializes them.
 */
static SDL_AppResult _init(GameState *gs)
{
    _tp_drawables = SDL_calloc(TURN_PHASE_COUNT, sizeof(TP_Drawables));
    if (!_tp_drawables)
    {
        SDL_Log("SDL_calloc failed!");
        return SDL_APP_FAILURE;
    }

    //
    // Planning
    //
    _tp_drawables[0].num = 2;
    _tp_drawables[0].drawables = SDL_calloc(_tp_drawables[0].num, sizeof(Drawable));
    if (!_tp_drawables[0].drawables)
    {
        SDL_Log("SDL_calloc failed!");
        return SDL_APP_FAILURE;
    }

    _tp_drawables[0].drawables[0] = ui_move_create();
    _tp_drawables[0].drawables[1] = mv_arrow_create();

    //
    // Moving
    //
    _tp_drawables[1].num = 1;
    _tp_drawables[1].drawables = SDL_calloc(_tp_drawables[1].num, sizeof(Drawable));
    if (!_tp_drawables[1].drawables)
    {
        SDL_Log("SDL_calloc failed!");
        return SDL_APP_FAILURE;
    }

    _tp_drawables[1].drawables[0] = tp_moving_create();

    //
    // Shooting
    //
    _tp_drawables[2].num = 1;
    _tp_drawables[2].drawables = SDL_calloc(_tp_drawables[2].num, sizeof(Drawable));
    if (!_tp_drawables[2].drawables)
    {
        SDL_Log("SDL_calloc failed!");
        return SDL_APP_FAILURE;
    }

    _tp_drawables[2].drawables[0] = tp_shooting_create();

    //
    // Set the current phase
    //
    gs->current_turn_phase = TURN_PHASE_PLANNING;

    //
    // Call the init functions of the drawables.
    //
    SDL_AppResult result;
    for (size_t i = 0; i < TURN_PHASE_COUNT; i++)
    {
        result = drawable_init(gs, _tp_drawables[i].drawables, _tp_drawables[i].num);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }
    }
    return SDL_APP_CONTINUE;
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