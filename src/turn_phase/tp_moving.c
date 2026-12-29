#include "game_state.h"
#include "drawable.h"
#include "move_seq.h"
#include "turn_phase.h"

static MoveSeq _move_seq = {0};

static SDL_AppResult _enter(GameState *gs)
{
    Starship *starship = gs_current_starship(gs);
    move_seq_setup(gs, starship->sequence, &starship->pose, &starship->sprite, &_move_seq);
    SDL_Log("tp current: %zu move: %d %d", gs->current_starship, *starship->sequence, *(starship->sequence + 1));

    //
    // Set the sequence to NULL ot prevent highlight fields during movement.
    //
    starship->sequence = NULL;

    return SDL_APP_CONTINUE;
}

static SDL_AppResult _update(GameState *gs, double delta_time)
{
    if (_move_seq.is_moving)
    {
        SDL_AppResult result = move_seq_update(gs, delta_time, &_move_seq);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }

        //
        // If we finished moving we go to the next spaceship
        //
        if (!_move_seq.is_moving)
        {
            return tp_request_advance();
        }
    }
    return SDL_APP_CONTINUE;
}

/**
 * The function creates the Drawable.
 */
Drawable tp_moving_create()
{
    SDL_Log("Moving: create");

    Drawable d = {0};
    d.enter = _enter;
    d.update = _update;
    return d;
}