#include "drawable.h"
#include "field.h"
#include "move_seq.h"

//
// The texture contains two arrows, a straight and a curved one.
//
static SDL_Texture *_texture = NULL;

static SDL_FRect ARR_STRAIGHT = {
    .x = 0,
    .y = 0,
    .w = 40,
    .h = 40,
};

static SDL_FRect ARR_RIGHT = {
    .x = 40,
    .y = 0,
    .w = 40,
    .h = 40,
};

/**
 * Create an initialize the texture.
 */
static SDL_AppResult _init(GameState *gs)
{
    //
    // Create the texture
    //
    SDL_Surface *surface = SDL_LoadPNG("assets/two-arrows.png");
    if (!surface)
    {
        SDL_Log("SDL_LoadPNG: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    _texture = SDL_CreateTextureFromSurface(gs->renderer, surface);
    if (!_texture)
    {
        SDL_Log("SDL_CreateTextureFromSurface: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_DestroySurface(surface);

    return SDL_APP_CONTINUE;
}

/**
 * The function cleanups the texture.
 */
static void _cleanup(GameState *gs)
{
    (void)gs;

    if (_texture != NULL)
    {
        SDL_DestroyTexture(_texture);
        _texture = NULL;
    }
}

/**
 * The function renders the texture.
 */
static SDL_AppResult _render(GameState *gs)
{
    Starship *starship = &gs->starships[gs->current_starship];

    if (starship->sequence != NULL)
    {
        bool forward = false;
        int dir = 0;

        int abs_dir = starship->pose.direction;
        SDL_Point field = starship->pose.field;

        for (int i = 0; i < MOVE_SEQ_MAX; i++)
        {
            const EMoveType type = starship->sequence[i];

            //
            // LEFT
            //
            if (type == E_MOVE_LEFT)
            {
                dir--;
                continue;
            }

            //
            // RIGHT
            //
            if (type == E_MOVE_RIGHT)
            {
                dir++;
                continue;
            }

            //
            // FORWARD OR STOP
            //
            SDL_assert(type == E_MOVE_FORWARD || type == E_MOVE_STOP);

            //
            // if we have a forward movement, we first collect for the turns.
            //
            if (forward)
            {
                const bool is_turn = SDL_abs(dir) == 3;
                const SDL_FRect *src = dir == 0 || is_turn ? &ARR_STRAIGHT : &ARR_RIGHT;
                const double angle = is_turn ? abs_dir * 60 + 180 : abs_dir * 60;
                SDL_FlipMode flip = dir < 0 && !is_turn ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

                // TODO: use pose instead of angle
                SDL_AppResult result = field_add_texture(gs, &field, _texture, src, angle, flip);
                if (result != SDL_APP_CONTINUE)
                {
                    return result;
                }
            }
            else
            {
                forward = true;
            }

            //
            // After we have drawn the pending moves, we check for stop.
            //
            if (type == E_MOVE_STOP)
            {
                break;
            }

            abs_dir += dir;
            dir = 0;

            //
            // The ui_move checks activates only valid buttons with:
            // move_seq_valid
            //
            if (!field_neighbor(gs, &field, abs_dir, &field))
            {
                continue;
            }
        }
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function creates the Drawable.
 */
Drawable mv_arrow_create()
{
    SDL_Log("move arrow: create");

    Drawable d = {0};
    d.init = _init;
    d.event = NULL;
    d.update = NULL;
    d.render = _render;
    d.cleanup = _cleanup;
    return d;
}