#ifndef BUTTON_H
#define BUTTON_H

#include <SDL3/SDL.h>

typedef SDL_AppResult BtnCallback(void *data1, void *data2);

typedef struct Button
{
    SDL_FRect rect;

    const char *text;
    SDL_FPoint txt_pos;

    bool mouse;

    bool active;

    BtnCallback *callback;

    void *data1;

    void *data2;
} Button;

void btn_setup(Button *btn, const char *text, const int w, const int h,
               BtnCallback *callback, void *data1, void *data2);

void btn_set_pos(Button *btn, const SDL_FPoint *pos);

SDL_AppResult btn_render(SDL_Renderer *renderer, const Button *btn);

SDL_AppResult btn_renders(SDL_Renderer *renderer, Button *btns, const size_t num);

SDL_AppResult btn_event(SDL_Event *event, Button *btn);

SDL_AppResult btn_events(SDL_Event *event, Button *btns, const size_t num);

void btn_reset(Button *btns, const size_t num);

#endif