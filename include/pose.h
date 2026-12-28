#ifndef POSE_H
#define POSE_H

#include <SDL3/SDL.h>

typedef struct Pose
{
    SDL_Point field;
    int direction;
} Pose;

void pose_setup(Pose *pose, const int x, const int y, const int direction);

//
// The macro is called with the pose value not with the pointer.
//
#define pose_neighbor(gs, p) field_neighbor((gs), &(p).field, (p).direction, &(p).field)

#endif