#include "drawable.h"
#include "button.h"
#include "layout.h"
#include "move_seq.h"
#include "turn_phase.h"

#define BTN_W 52
#define BTN_H 52

#define NUM_BTN 1

static Button _buttons[NUM_BTN];

static ButtonCtx _btn_ctx;

/**
 * The callback function for the ok button click event.
 */
static SDL_AppResult _callback_ok(void *data1, void *data2)
{
    (void)data1;
    (void)data2;

    return tp_request_advance();
}

/**
 * Initialize the buttons.
 */
static SDL_AppResult _init(GameState *gs)
{
    SDL_AppResult result = btn_init_ctx(gs->renderer, BTN_W, BTN_H, &_btn_ctx);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    SDL_FPoint btn_pos;
    layout_center(&gs->ui, (float)BTN_W, (float)BTN_H, &btn_pos);

    btn_setup(&_buttons[0], &_btn_ctx, "OK", BTN_W, BTN_H, _callback_ok, gs, (void *)NULL);
    btn_set_pos(&_buttons[0], &btn_pos);

    return SDL_APP_CONTINUE;
}

/**
 * Render the buttons.
 */
static SDL_AppResult _render(GameState *gs)
{
    return btn_renders(gs->renderer, _buttons, NUM_BTN);
}

/**
 * Handle the button events.
 */
static SDL_AppResult _event(GameState *gs, SDL_Event *event)
{
    (void)gs;

    return btn_events(event, _buttons, NUM_BTN);
}

/**
 * The function frees the memory.
 */
static void _cleanup(GameState *gs)
{
    (void)gs;

    btn_cleanup_ctx(&_btn_ctx);
}

/**
 * The function creates the Drawable.
 */
Drawable ui_targeting_create()
{
    SDL_Log("UI: create");

    Drawable d = {0};
    d.init = _init;
    d.event = _event;
    d.render = _render;
    d.cleanup = _cleanup;
    return d;
}