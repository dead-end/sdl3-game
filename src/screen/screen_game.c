#include "game_state.h"
#include "screen_manager.h"
#include "drawable.h"
#include "ui.h"
#include "turn_phase.h"
#include "field.h"

#define NUM_DRAWABLES 8

// TODO: maybe we can store the parameter separately.
typedef struct State
{
    Drawable drawables[NUM_DRAWABLES];
    GameState gs;

} State;

static State *_state = NULL;

/**
 * The function ensures that all Drawables have not a enter function. Currently
 * they are only supported for turn phases.
 */
static SDL_AppResult _ensure_no_enter(const Drawable drawables[], const size_t num)
{
    for (size_t i = 0; i < num; i++)
    {
        if (drawables[i].enter)
        {
            SDL_Log("Drawable with enter function: %zu", i);
            return SDL_APP_FAILURE;
        }
    }
    return SDL_APP_CONTINUE;
}

/**
 * The init function for the screen.
 */
static SDL_AppResult _init(SDL_Renderer *renderer)
{
    (void)renderer;

    SDL_AppResult result;

    SDL_Log("GameScreen: init");

    _state = SDL_calloc(1, sizeof(State));
    if (!_state)
    {
        SDL_Log("Unable to allocate state!");
        return SDL_APP_FAILURE;
    }

    result = gs_setup(&_state->gs, renderer);
    if (SDL_APP_CONTINUE != result)
    {
        return result;
    }

    //
    // The fields are allocated separately
    //
    result = field_init(&_state->gs);
    if (SDL_APP_CONTINUE != result)
    {
        return result;
    }

    // TODO: rename lowercase
    // TODO: use pointer
    _state->drawables[0] = Camera_Create();
    _state->drawables[1] = Background_Create();
    _state->drawables[2] = Stars_Create();
    _state->drawables[3] = Hexagons_Create();
    _state->drawables[4] = Highlight_Create();
    _state->drawables[5] = Spaceship_Create();
    _state->drawables[6] = ui_background_create();
    _state->drawables[7] = turn_phase_create();

    //
    // TODO: Maybe support enter for screens.
    //
    result = _ensure_no_enter(_state->drawables, NUM_DRAWABLES);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    return drawable_init(&_state->gs, _state->drawables, NUM_DRAWABLES);
}

/**
 * The event function for the screen.
 */
static SDL_AppResult _event(SDL_Event *event)
{
    //
    // Check for quit or screen change
    //
    switch (event->type)
    {
    case SDL_EVENT_KEY_DOWN:
        switch (event->key.key)
        {
            // TODO: replace for ipad
        case SDLK_ESCAPE:
            return SDL_APP_SUCCESS;

            // TODO: remove
        case SDLK_SPACE:
            sm_change_screen(SCREEN_START);
            return SDL_APP_CONTINUE;
        }
        break;
    }

    return drawable_event(&_state->gs, _state->drawables, NUM_DRAWABLES, event);
}

/**
 * The update function for the screen.
 */
static SDL_AppResult _update(double delta_time)
{
    return drawable_update(&_state->gs, _state->drawables, NUM_DRAWABLES, delta_time);
}

/**
 * The render function for the screen.
 */
static SDL_AppResult _render()
{
    return drawable_render(&_state->gs, _state->drawables, NUM_DRAWABLES);
}

/**
 * Cleanup function to free the screen state.
 */
static void _cleanup(GameState *gs)
{
    SDL_Log("GameScreen: cleanup");

    if (!_state)
    {
        return;
    }

    drawable_cleanup(gs, _state->drawables, NUM_DRAWABLES);

    //
    // The fields are allocated separately
    //
    field_cleanup(&_state->gs);
    SDL_free(_state);
    _state = NULL;
}

/**
 * Factory function to create the screen structure.
 */
Screen ScreenGame_Create(void)
{
    SDL_Log("GameScreen: create");

    Screen s = {0};
    s.init = _init;
    s.event = _event;
    s.update = _update;
    s.render = _render;
    s.cleanup = _cleanup;
    return s;
}
