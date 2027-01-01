#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <SDL3/SDL.h>

#include "pose.h"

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
 * The definition of a sprite.
 */
typedef struct Sprite
{
    int current_frame;
    int num_frames;
    double frame_duration;
    double animation_timer;

    SDL_Texture *sheet;

    //
    // The rect of the current frame
    //
    SDL_FRect src;

    //
    // The absolute position of the sprite
    //
    SDL_FRect abs;

    //
    // The angle for the rotation of the sprite
    //
    double angle;
} Sprite;

typedef enum EMoveType
{
    E_MOVE_STOP = 0,
    E_MOVE_RIGHT,
    E_MOVE_LEFT,
    E_MOVE_FORWARD
} EMoveType;

/**
 * The definition of a starship.
 */
typedef struct Starship
{
    Pose pose;
    Sprite sprite;

    const EMoveType *sequence;
} Starship;

/**
 * The definition of the turn phases.
 */
typedef enum TurnPhase
{
    TURN_PHASE_PLANNING = 0,
    TURN_PHASE_MOVING,
    TURN_PHASE_TARGETING,
    TURN_PHASE_SHOOTING,
    TURN_PHASE_COUNT
} TurnPhase;

/**
 * The definition of the core structure of the game.
 */
typedef struct GameState
{
    SDL_Renderer *renderer;
    Uint32 pixelFormat;

    SDL_FRect camera;
    SDL_FRect ui;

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

    size_t num_starships;
    Starship *starships;
    size_t current_starship;
} GameState;

/**
 * The definition of a drawable, which represents the core lifecycle.
 */
typedef struct Drawable
{
    SDL_AppResult (*init)(GameState *gs);

    SDL_AppResult (*enter)(GameState *gs);

    SDL_AppResult (*event)(GameState *gs, SDL_Event *event);

    SDL_AppResult (*update)(GameState *gs, double delta_time);

    SDL_AppResult (*render)(GameState *gs);

    void (*cleanup)(GameState *gs);
} Drawable;

#endif