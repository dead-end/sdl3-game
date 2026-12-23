#include "drawable.h"
#include "button.h"
#include "layout.h"
#include "move_seq.h"
#include "turn_phase.h"

#define NUM_BTN 6
static Button _buttons[NUM_BTN];

static ButtonCtx _btn_ctx;

#define BTN_W 52
#define BTN_H 52

/**
 * The callback function for the button click event.
 */
static SDL_AppResult _callback(void *data1, void *data2)
{
    GameState *gs = (GameState *)data1;
    const EMoveType *move = (const EMoveType *)data2;

    gs->starships[gs->current_starship].sequence = move;

    tp_advance(gs);

    return SDL_APP_CONTINUE;
}

/**
 * The function does the setup for the buttons.
 */
static void _setup_move_btns(GameState *gs, const SDL_FRect *container, ButtonCtx *btn_ctx)
{
    SDL_FPoint grid_pos;
    SDL_FPoint btn_pos;

    //
    // The layout
    //
    LayoutGrid grid = {
        .num_item_x = 3,
        .num_item_y = 2,
        .item_w = BTN_W,
        .item_h = BTN_H,
        .space = 2.0,
    };

    layout_grid_center(&grid, container, &grid_pos);

    //
    // The 6 move buttons
    //
    btn_setup(&_buttons[0], btn_ctx, "L", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_LEFT);
    layout_grid_item(&grid, &grid_pos, 0, 0, &btn_pos);
    btn_set_pos(&_buttons[0], &btn_pos);

    btn_setup(&_buttons[1], btn_ctx, "F", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_FORWARD);
    layout_grid_item(&grid, &grid_pos, 1, 0, &btn_pos);
    btn_set_pos(&_buttons[1], &btn_pos);

    btn_setup(&_buttons[2], btn_ctx, "R", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_RIGHT);
    layout_grid_item(&grid, &grid_pos, 2, 0, &btn_pos);
    btn_set_pos(&_buttons[2], &btn_pos);

    btn_setup(&_buttons[3], btn_ctx, "HL", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_HARD_LEFT);
    layout_grid_item(&grid, &grid_pos, 0, 1, &btn_pos);
    btn_set_pos(&_buttons[3], &btn_pos);

    btn_setup(&_buttons[4], btn_ctx, "T", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_TURN);
    layout_grid_item(&grid, &grid_pos, 1, 1, &btn_pos);
    btn_set_pos(&_buttons[4], &btn_pos);

    btn_setup(&_buttons[5], btn_ctx, "HR", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_HARD_RIGHT);
    layout_grid_item(&grid, &grid_pos, 2, 1, &btn_pos);
    btn_set_pos(&_buttons[5], &btn_pos);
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

    _setup_move_btns(gs, &gs->ui, &_btn_ctx);

    return SDL_APP_CONTINUE;
}

/**
 * Render the buttons.
 */
static SDL_AppResult _render(GameState *gs)
{
    SDL_AppResult result;

    for (size_t i = 0; i < NUM_BTN; i++)
    {
        result = btn_render(gs->renderer, &_buttons[i]);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }
    }

    return SDL_APP_CONTINUE;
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
static void _cleanup()
{
    btn_cleanup_ctx(&_btn_ctx);
}

/**
 * The function creates the Drawable.
 */
Drawable ui_move_create()
{
    SDL_Log("UI: create");

    Drawable d = {0};
    d.init = _init;
    d.event = _event;
    d.update = NULL;
    d.render = _render;
    d.cleanup = _cleanup;
    return d;
}