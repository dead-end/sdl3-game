#include "game_state.h"
#include "drawable.h"
#include "move_seq.h"
#include "turn_phase.h"

static MoveSeq _move_seq = {0};

static SDL_AppResult _update(GameState *gs, double delta_time)
{
    if (!_move_seq.is_moving)
    {
        Starship *starship = &gs->starships[gs->current_starship];
        move_seq_setup(gs, starship->sequence, &starship->pose, &starship->sprite, &_move_seq);
        SDL_Log("tp current: %zu move: %d %d", gs->current_starship, *starship->sequence, *(starship->sequence + 1));

        //
        // Set the sequence to NULL ot prevent highlight fields during movement.
        //
        starship->sequence = NULL;
    }

    SDL_AppResult result;
    if (_move_seq.is_moving)
    {
        result = move_seq_update(gs, delta_time, &_move_seq);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }

        //
        // If we finished moving we go to the next spaceship
        //
        if (!_move_seq.is_moving)
        {
            return tp_advance(gs);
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
    d.init = NULL;
    d.event = NULL;
    d.update = _update;
    d.render = NULL;
    d.cleanup = NULL;
    return d;
}