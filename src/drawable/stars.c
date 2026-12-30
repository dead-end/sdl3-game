#include "drawable.h"

#define MAX_SIZE 2

typedef struct
{
    float x, y;
    float size;
    float speed;
    Uint8 alpha;
} Star;

static Star *_stars = NULL;

static size_t _stars_num;

static SDL_FPoint _camera_last;

/**
 * The function copies the current camera position to the last camera position.
 */
void _camera_set_last(GameState *gs)
{
    _camera_last.x = gs->camera.x;
    _camera_last.y = gs->camera.y;
}

/**
 * The function checks if the camera has moved.
 */
static bool _camera_has_moved(GameState *gs)
{
    return gs->camera.x != _camera_last.x ||
           gs->camera.y != _camera_last.y;
}

/**
 * The function returns the delta of the camera movement.
 */
static SDL_FPoint _camera_delta_move(GameState *gs)
{
    SDL_FPoint delta = {
        .x = -gs->camera.x + _camera_last.x,
        .y = -gs->camera.y + _camera_last.y,
    };

    return delta;
}

/**
 * The function initializes the drawable.
 */
static SDL_AppResult _init(GameState *gs)
{
    //
    // We calculate the number of stars with a density
    //
    _stars_num = (int)(gs->camera.w * gs->camera.h * 0.0003);

    //
    // Allocate memory
    //
    _stars = SDL_calloc(_stars_num, sizeof(Star));
    if (!_stars)
    {
        SDL_Log("Unable to allocate stars!");
        return SDL_APP_FAILURE;
    }

    //
    // Initialize the stars
    //
    for (size_t i = 0; i < _stars_num; i++)
    {

        _stars[i].x = SDL_rand(gs->camera.w);
        _stars[i].y = SDL_rand(gs->camera.h);
        _stars[i].speed = 0.2 * SDL_randf();
        _stars[i].size = SDL_rand(MAX_SIZE) + 1;
        _stars[i].alpha = SDL_rand(155) + 100;
    }

    //
    // Initialize the last camera position
    //
    _camera_set_last(gs);

    return SDL_APP_CONTINUE;
}

/**
 * The function frees the memory.
 */
static void _cleanup(GameState *gs)
{
    (void)gs;

    if (_stars)
    {
        SDL_free(_stars);
    }
}

/**
 * The function updates the star positions on the camera.
 */
static SDL_AppResult _update(GameState *gs, double delta_time)
{
    (void)delta_time;

    //
    // If the camera did not change, we have nothing to do.
    //
    if (!_camera_has_moved(gs))
    {
        return SDL_APP_CONTINUE;
    }

    //
    // Get the relative camera position change
    //
    SDL_FPoint delta = _camera_delta_move(gs);

    SDL_Log("moved: %f %f", delta.x, delta.y);

    SDL_FPoint new_star_pos;

    for (size_t i = 0; i < _stars_num; i++)
    {
        new_star_pos.x = _stars[i].x + delta.x * _stars[i].size / (MAX_SIZE + 1.0f) * _stars[i].speed;
        new_star_pos.y = _stars[i].y + delta.y * _stars[i].size / (MAX_SIZE + 1.0f) * _stars[i].speed;

        new_star_pos.x = SDL_fmodf(new_star_pos.x, gs->camera.w);
        if (new_star_pos.x < 0.0f)
        {
            new_star_pos.x += gs->camera.w;
        }

        new_star_pos.y = SDL_fmodf(new_star_pos.y, gs->camera.h);
        if (new_star_pos.y < 0.0f)
        {
            new_star_pos.y += gs->camera.h;
        }

        _stars[i].x = new_star_pos.x;
        _stars[i].y = new_star_pos.y;
    }

    //
    // update the last camera position
    //
    _camera_set_last(gs);

    return SDL_APP_CONTINUE;
}

/**
 * The function does the drawing of the stars.
 */
static SDL_AppResult _render(GameState *gs)
{
    //
    // Save the old blend mode, before we set the new one.
    //
    SDL_BlendMode old_blend_mode;
    if (!SDL_GetRenderDrawBlendMode(gs->renderer, &old_blend_mode))
    {
        SDL_Log("SDL_GetRenderDrawBlendMode: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_assert(old_blend_mode != SDL_BLENDMODE_BLEND);

    //
    // Without the blend mode all stars have the same alpha value, which means
    // that they have the same brightness.
    //
    if (!SDL_SetRenderDrawBlendMode(gs->renderer, SDL_BLENDMODE_BLEND))
    {
        SDL_Log("SDL_SetRenderDrawBlendMode: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    for (size_t i = 0; i < _stars_num; i++)
    {
        if (!SDL_SetRenderDrawColor(gs->renderer, 255, 255, 255, _stars[i].alpha))
        {
            SDL_Log("SDL_SetRenderDrawColor: %s", SDL_GetError());
            return SDL_APP_FAILURE;
        }

        SDL_FRect starRect = {_stars[i].x, _stars[i].y, _stars[i].size, _stars[i].size};

        if (!SDL_RenderFillRect(gs->renderer, &starRect))
        {
            SDL_Log("SDL_RenderFillRect: %s", SDL_GetError());
            return SDL_APP_FAILURE;
        }
    }

    //
    // Reset the old blend mode
    //
    if (!SDL_SetRenderDrawBlendMode(gs->renderer, old_blend_mode))
    {
        SDL_Log("SDL_SetRenderDrawBlendMode: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function creates the Drawable.
 */
Drawable Stars_Create()
{
    SDL_Log("Stars: create");

    Drawable d = {0};
    d.init = _init;
    d.event = NULL;
    d.update = _update;
    d.render = _render;
    d.cleanup = _cleanup;
    return d;
}