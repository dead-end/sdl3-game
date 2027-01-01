#include <SDL3/SDL.h>

#include "global.h"
#include "button.h"
#include "layout.h"
#include "texture.h"

//
// The definition of the character sizes. These are the sizes of:
// SDL_RenderDebugText
//
#define CHAR_W 8
#define CHAR_H 8

const SDL_Color COL_BG_NORMAL = {
    .a = 40,
    .b = 40,
    .g = 40,
    .r = 255,
};

const SDL_Color COL_BG_HIGHLIGHT = {
    .a = 60,
    .b = 60,
    .g = 60,
    .r = 255,
};

const SDL_Color COL_BG_INACTIVE = {
    .a = 80,
    .b = 80,
    .g = 80,
    .r = 255,
};

const SDL_Color COL_TEX_NORMAL = {
    .a = 200,
    .b = 200,
    .g = 200,
    .r = 255,
};

const SDL_Color COL_TEX_INACTIVE = {
    .a = 150,
    .b = 150,
    .g = 150,
    .r = 255,
};

//
// Maximum size of buttons
//
#define BTN_W 128
#define BTN_H 32

//
// The textures for the buttons
//
static SDL_Texture *_tex_normal;
static SDL_Texture *_tex_heighlight;
static SDL_Texture *_tex_inactive;

/**
 * The init function creates the textures and stores them in the button context.
 */
static SDL_AppResult _init(SDL_Renderer *renderer)
{
    SDL_AppResult result;

    //
    // Create the foreground texture
    //
    result = texture_create_fill(renderer, &_tex_normal, BTN_W, BTN_H, &COL_BG_NORMAL);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    //
    // Create the background texture
    //
    result = texture_create_fill(renderer, &_tex_heighlight, BTN_W, BTN_H, &COL_BG_HIGHLIGHT);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    //
    // Create the inactive texture
    //
    result = texture_create_fill(renderer, &_tex_inactive, BTN_W, BTN_H, &COL_BG_INACTIVE);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function initializes the button. It does not set the position.
 */
void btn_setup(Button *btn, const char *text, const int w, const int h,
               BtnCallback *callback, void *data1, void *data2)
{
    btn->data1 = data1;
    btn->data2 = data2;
    btn->text = text;
    btn->callback = callback;
    btn->mouse = false;
    btn->active = true;

    //
    // Ensure that the button size is ok.
    //
    SDL_assert(w <= BTN_W && h <= BTN_H);

    btn->rect.w = w;
    btn->rect.h = h;
}

/**
 * The function sets the position of a button. This requires to compute the
 * position of the text of the button.
 */
void btn_set_pos(Button *btn, const SDL_FPoint *pos)
{
    btn->rect.x = pos->x;
    btn->rect.y = pos->y;

    layout_text_frect(&btn->rect, btn->text, CHAR_W, CHAR_H, &btn->txt_pos);
}

/**
 * The function implements the event handling of a button. This means highlight
 * the button and call the callback function on click.
 */
SDL_AppResult btn_event(SDL_Event *event, Button *btn)
{
    SDL_FPoint mouse;

    //
    // inactive buttons have no events
    //
    if (!btn->active)
    {
        return SDL_APP_CONTINUE;
    }

    switch (event->type)
    {
        //
        // Click event
        //
    case SDL_EVENT_MOUSE_BUTTON_DOWN:

        mouse.x = event->motion.x;
        mouse.y = event->motion.y;

        if (SDL_PointInRectFloat(&mouse, &btn->rect))
        {
            return btn->callback(btn->data1, btn->data2);
        }
        break;

        //
        // Highlight
        //
    case SDL_EVENT_MOUSE_MOTION:
        mouse.x = event->motion.x;
        mouse.y = event->motion.y;

        btn->mouse = SDL_PointInRectFloat(&mouse, &btn->rect);

        break;
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function is called with an array of buttons and delegate the event to each button.
 */
SDL_AppResult btn_events(SDL_Event *event, Button *btns, const size_t num)
{
    SDL_AppResult result;

    for (size_t i = 0; i < num; i++)
    {
        result = btn_event(event, &btns[i]);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function renders a button.
 */
SDL_AppResult btn_render(SDL_Renderer *renderer, const Button *btn)
{
    SDL_Texture *texture;
    const SDL_Color *col_txt;

    //
    // Select the texture and the text color depending on the button status.
    //
    if (!btn->active)
    {
        texture = _tex_inactive;
        col_txt = &COL_TEX_INACTIVE;
    }
    else
    {
        texture = btn->mouse ? _tex_heighlight : _tex_normal;
        col_txt = &COL_TEX_NORMAL;
    }

    const SDL_FRect src = {
        .x = 0,
        .y = 0,
        .w = btn->rect.w,
        .h = btn->rect.h,
    };

    //
    // Render the background as a texture
    //
    if (!SDL_RenderTexture(renderer, texture, &src, &btn->rect))
    {
        SDL_Log("SDL_RenderTexture: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    //
    // Write the label
    //
    if (!SDL_SetRenderDrawColor(renderer, col_txt->a, col_txt->b, col_txt->g, col_txt->r))
    {
        SDL_Log("SDL_SetRenderDrawColor: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_RenderDebugText(renderer, btn->txt_pos.x, btn->txt_pos.y, btn->text))
    {
        SDL_Log("SDL_RenderDebugText: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function is called with an array of buttons and delegate the event to each button.
 */
SDL_AppResult btn_renders(SDL_Renderer *renderer, Button *btns, const size_t num)
{
    SDL_AppResult result;

    for (size_t i = 0; i < num; i++)
    {
        result = btn_render(renderer, &btns[i]);
        if (result != SDL_APP_CONTINUE)
        {
            return result;
        }
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function resets the mouse flag.
 */
void btn_reset(Button *btns, const size_t num)
{
    for (size_t i = 0; i < num; i++)
    {
        btns[i].mouse = false;
    }
}

/**
 * The function frees the textures.
 */
static void _cleanup(void)
{
    SDL_Log("Button cleanup");

    //
    // texture normal
    //
    if (_tex_normal)
    {
        SDL_DestroyTexture(_tex_normal);
    }
    _tex_normal = NULL;

    //
    // texture highlight
    //
    if (_tex_heighlight)
    {
        SDL_DestroyTexture(_tex_heighlight);
    }
    _tex_heighlight = NULL;

    //
    // texture inactive
    //
    if (_tex_inactive)
    {
        SDL_DestroyTexture(_tex_inactive);
    }
    _tex_inactive = NULL;
}

Global button_create(void)
{
    SDL_Log("Screen manager: create");

    Global s = {0};
    s.init = _init;
    s.cleanup = _cleanup;
    return s;
}