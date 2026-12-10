#include "game_types.h"
#include "pose.h"

#include "drawable.h"
#include "field.h"
#include "sprite.h"
#include "move_seq.h"

static MoveSeq _move_seq = {0};

static Sprite _sprite;

static int _current = 0;

/**
 * The callback function for the movement ui for the current spaceship.
 */
void spaceship_move(GameState *gs, const EMoveType *move)
{
    if (!_move_seq.is_moving)
    {
        move_seq_setup(gs, move, &gs->starships[_current].pose, &gs->starships[_current].sprite, &_move_seq);
    }
}

/**
 * The function initializes the drawable.
 */
static SDL_AppResult _init(GameState *gs)
{

    const SDL_AppResult result = sprite_init(gs, &_sprite, "assets/spaceship.png", 4, 0.15);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    gs->num_starships = 2;

    gs->starships = SDL_calloc(gs->num_starships, sizeof(Starship));
    if (!gs->starships)
    {
        SDL_Log("Unable to allocate stars!");
        return SDL_APP_FAILURE;
    }

    gs->starships[0].sprite = _sprite;
    pose_setup(&gs->starships[0].pose, 5, 5, 0);
    sprite_on_field(gs, &gs->starships[0].pose, &gs->starships[0].sprite);

    gs->starships[1].sprite = _sprite;
    pose_setup(&gs->starships[1].pose, 6, 6, 1);
    sprite_on_field(gs, &gs->starships[1].pose, &gs->starships[1].sprite);

    return SDL_APP_CONTINUE;
}

static void _cleanup(GameState *gs)
{
    //
    // Cleanup the spaceships
    //
    if (gs->starships)
    {
        SDL_free(gs->starships);
        gs->starships = NULL;
    }

    //
    // Cleanup the sprite
    //
    sprite_cleanup(&_sprite);
}

/**
 * The function is an event callback.
 */
static SDL_AppResult _event(GameState *gs, SDL_Event *event)
{
    switch (event->type)
    {

    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if (event->button.button == SDL_BUTTON_LEFT)
        {
            SDL_FPoint m = {
                .x = event->motion.x,
                .y = event->motion.y};

            SDL_Point p;
            field_from_pixel(gs, &m, &p);

            SDL_Log("field: %d / %d mouse: %f / %f", p.x, p.y, m.x, m.y);
        }
        break;
    }

    return SDL_APP_CONTINUE;
}

static SDL_AppResult _update(GameState *gs, double delta_time)
{
    //
    // The sprite update selects the current part of the texture
    //
    for (size_t i = 0; i < gs->num_starships; i++)
    {
        sprite_update(&gs->starships[i].sprite, delta_time);
    }

    //
    // If a spaceship is moving, we need the new position
    //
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
            _current = (_current + 1) % gs->num_starships;
        }
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function renders the sprites of the spaceship.
 */
static SDL_AppResult _render(GameState *gs)
{
    SDL_AppResult result;

    for (size_t i = 0; i < gs->num_starships; i++)
    {
        result = sprite_render(gs, &gs->starships[i].sprite);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }
    }

    return SDL_APP_CONTINUE;
}

Drawable Spaceship_Create()
{
    SDL_Log("Ship: create");

    Drawable d = {0};
    d.init = _init;
    d.event = _event;
    d.update = _update;
    d.render = _render;
    d.cleanup = _cleanup;
    return d;
}