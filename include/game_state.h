#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <SDL3/SDL.h>

#include "turn_phase.h"
#include "pose.h"
#include "sprite.h"

typedef struct Starship
{
    Pose pose;
    Sprite sprite;
} Starship;

/**
 * The definition of the field.
 *
 * The Field is part of the GameState and the Field functions use the
 * GameState. So it is not possible to define the Field struct with the Field
 * functions.
 */
typedef struct Field
{
    SDL_Point hex;
} Field;

/**
 * The state for the game screen
 */
typedef struct GameState
{
    SDL_Renderer *renderer;
    Uint32 pixelFormat;

    SDL_FRect camera;

    float board_w;
    float board_h;

    //
    // The outer radius of the hex.
    //
    int size;

    //
    // The distance between the centers of two vertical hexagons, which means two
    // hexagon on top of each other.
    //
    float vSpace;

    //
    // The distance between the centers of two horizontal hexagons. The hexagons
    // have an offset to the top or the bottom.
    //
    float hSpace;

    //
    // The size from the left corner to the right corner.
    //
    float width;

    //
    // The size from the top to the bottom edge of the hex. This is also the
    // inner radius.
    //
    float height;

    //
    // The number of fields / hexagons.
    //
    SDL_Point fields_num;

    //
    //
    //
    Field **field;

    SDL_FPoint field_origin;

    TurnPhase current_turn_phase;

    int num_starships;
    Starship starships[];
} GameState;

#define SQRT_D_3 1.7320508075688772935
#define SQRT_f_3 1.7320508f

SDL_AppResult gs_setup(GameState *gs, SDL_Renderer *renderer);

void gs_frect_to_camera(const GameState *gs, SDL_FRect *r);

#endif