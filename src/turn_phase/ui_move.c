#include "drawable.h"
#include "button.h"
#include "layout.h"
#include "move_seq.h"
#include "turn_phase.h"

#define BTN_W 52
#define BTN_H 52

#define NUM_BTN 7

#define BTN_OK 6

static Button _buttons[NUM_BTN];

/**
 * The callback function for the direction button click event.
 */
static SDL_AppResult _callback(void *data1, void *data2)
{
    GameState *gs = (GameState *)data1;
    const EMoveType *move = (const EMoveType *)data2;

    Starship *starship = &gs->starships[gs->current_starship];

    //
    // If we click a second time on a button, we deselect the direction.
    //
    // We check the address to check if the same button is clicked.
    //
    if (starship->sequence == move)
    {
        starship->sequence = NULL;
        _buttons[BTN_OK].active = false;
    }
    else
    {
        starship->sequence = move;
        _buttons[BTN_OK].active = true;
    }

    return SDL_APP_CONTINUE;
}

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
    SDL_FPoint grid_pos;
    SDL_FPoint btn_pos;

    //
    // The layout
    //
    LayoutGrid grid = {
        .num_item_x = 3,
        .num_item_y = 3,
        .item_w = BTN_W,
        .item_h = BTN_H,
        .space = 2.0,
    };

    layout_grid_center(&grid, &gs->ui, &grid_pos);

    //
    // The 6 move buttons
    //
    btn_setup(&_buttons[0], "L", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_LEFT);
    layout_grid_item(&grid, &grid_pos, 0, 0, &btn_pos);
    btn_set_pos(&_buttons[0], &btn_pos);

    btn_setup(&_buttons[1], "F", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_FORWARD);
    layout_grid_item(&grid, &grid_pos, 1, 0, &btn_pos);
    btn_set_pos(&_buttons[1], &btn_pos);

    btn_setup(&_buttons[2], "R", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_RIGHT);
    layout_grid_item(&grid, &grid_pos, 2, 0, &btn_pos);
    btn_set_pos(&_buttons[2], &btn_pos);

    btn_setup(&_buttons[3], "HL", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_HARD_LEFT);
    layout_grid_item(&grid, &grid_pos, 0, 1, &btn_pos);
    btn_set_pos(&_buttons[3], &btn_pos);

    btn_setup(&_buttons[4], "T", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_TURN);
    layout_grid_item(&grid, &grid_pos, 1, 1, &btn_pos);
    btn_set_pos(&_buttons[4], &btn_pos);

    btn_setup(&_buttons[5], "HR", BTN_W, BTN_H, _callback, gs, (void *)MOVE_SEQ_HARD_RIGHT);
    layout_grid_item(&grid, &grid_pos, 2, 1, &btn_pos);
    btn_set_pos(&_buttons[5], &btn_pos);

    //
    // Button: OK
    //
    btn_setup(&_buttons[6], "OK", BTN_W, BTN_H, _callback_ok, gs, (void *)NULL);
    layout_grid_item(&grid, &grid_pos, 1, 2, &btn_pos);
    btn_set_pos(&_buttons[6], &btn_pos);

    return SDL_APP_CONTINUE;
}

/**
 * When we enter the phase, we check if the buttons are active, depending on
 * the new position of the starship.
 */
static SDL_AppResult _enter(GameState *gs)
{
    _buttons[0].active = move_seq_valid(gs, MOVE_SEQ_LEFT);
    _buttons[1].active = move_seq_valid(gs, MOVE_SEQ_FORWARD);
    _buttons[2].active = move_seq_valid(gs, MOVE_SEQ_RIGHT);
    _buttons[3].active = move_seq_valid(gs, MOVE_SEQ_HARD_LEFT);
    _buttons[4].active = move_seq_valid(gs, MOVE_SEQ_TURN);
    _buttons[5].active = move_seq_valid(gs, MOVE_SEQ_HARD_RIGHT);

    _buttons[6].active = false;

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
 * The function creates the Drawable.
 */
Drawable ui_move_create()
{
    SDL_Log("UI: create");

    Drawable d = {0};
    d.init = _init;
    d.enter = _enter;
    d.event = _event;
    d.render = _render;
    return d;
}