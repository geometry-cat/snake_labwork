#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <stdbool.h>

typedef struct {
    int x;
    int y;
} vec2i;

typedef struct {
    bool paused;
    bool display_debug_info;
    vec2i head_pos;
    // moving_direction, score etc.
    vec2i move_direction;
} game_state;

#endif