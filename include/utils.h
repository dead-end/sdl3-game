#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

/**
 * The state for the game screen
 */

#define SQRT_D_3 1.7320508075688772935
#define SQRT_f_3 1.7320508f

//
// The macros are used to store int values in a void* pointer.
//
#define PTR_FROM_INT(val) ((void *)(intptr_t)(val))
#define PTR_TO_INT(ptr) ((int)(intptr_t)(ptr))

#endif