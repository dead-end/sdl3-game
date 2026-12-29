#include <SDL3/SDL.h>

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

const SDL_Color COL_TXT_NORMAL = {
    .a = 200,
    .b = 200,
    .g = 200,
    .r = 255,
};

const SDL_Color COL_TXT_INACTIVE = {
    .a = 150,
    .b = 150,
    .g = 150,
    .r = 255,
};

/**
 * The init function creates the textures and stores them in the button context.
 */
// TODO: Maybe the context should be allocated here.
SDL_AppResult btn_init_ctx(SDL_Renderer *renderer, const int w, const int h, ButtonCtx *btn_ctx)
{
    SDL_AppResult result;

    //
    // Create the foreground texture
    //
    result = texture_create_fill(renderer, &btn_ctx->texture_nl, w, h, &COL_BG_NORMAL);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    //
    // Create the background texture
    //
    result = texture_create_fill(renderer, &btn_ctx->texture_hl, w, h, &COL_BG_HIGHLIGHT);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    //
    // Create the inactive texture
    //
    result = texture_create_fill(renderer, &btn_ctx->texture_ia, w, h, &COL_BG_INACTIVE);
    if (result != SDL_APP_CONTINUE)
    {
        return result;
    }

    return SDL_APP_CONTINUE;
}

/**
 * The function initializes the button. It does not set the position.
 */
void btn_setup(Button *btn, const ButtonCtx *btn_ctx, const char *text, const int w, const int h,
               BtnCallback *callback, void *data1, void *data2)
{
    btn->ctx = btn_ctx;
    btn->data1 = data1;
    btn->data2 = data2;
    btn->text = text;
    btn->callback = callback;
    btn->mouse = false;
    btn->active = true;

    SDL_assert(w <= btn->ctx->texture_nl->w && h <= btn->ctx->texture_nl->h);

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
        texture = btn->ctx->texture_ia;
        col_txt = &COL_TXT_INACTIVE;
    }
    else
    {
        texture = btn->mouse ? btn->ctx->texture_hl : btn->ctx->texture_nl;
        col_txt = &COL_TXT_NORMAL;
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
 * The function frees the textures.
 */
void btn_cleanup_ctx(ButtonCtx *btn_ctx)
{
    SDL_Log("Button cleanup");

    if (!btn_ctx)
    {
        return;
    }

    //
    // texture normal
    //
    if (btn_ctx->texture_nl)
    {
        SDL_DestroyTexture(btn_ctx->texture_nl);
    }
    btn_ctx->texture_nl = NULL;

    //
    // texture highlight
    //
    if (btn_ctx->texture_hl)
    {
        SDL_DestroyTexture(btn_ctx->texture_hl);
    }
    btn_ctx->texture_hl = NULL;

    //
    // texture inactive
    //
    if (btn_ctx->texture_ia)
    {
        SDL_DestroyTexture(btn_ctx->texture_ia);
    }
    btn_ctx->texture_ia = NULL;
}