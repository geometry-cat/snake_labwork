#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <stdbool.h>
#include <raylib.h>

typedef struct {
    int x;
    int y;
} vec2i;

enum Move {
    NONE = 0,
    UP = 1,
    DOWN,
    LEFT,
    RIGHT
};

typedef struct {
    int grid_width;
    int grid_height;
    int cell_size;
    float time_per_move;
} options;

typedef struct {
    int width;
    int height;
} screen_size;

typedef struct {
    vec2i head_pos;
    vec2i move_direction;
    vec2i prev_move_direction;
    Vector2 snake_timer;
    int snake_size;
    vec2i *snake_body;
} player;

typedef struct {
    bool paused;
    bool display_debug_info;
    int win_state;
    int highest_score;

    options options;
    screen_size screen_size;
    player player;

    vec2i apple_pos;

    int move_buffer_sz;
    int move_buffer_cap;
    enum Move *move_buffer;
} game_state;

bool vec2i_eq(vec2i, vec2i);

void set_random_head_direction(game_state*);
vec2i get_random_position_on_board(int, int);
vec2i get_random_free_position_on_board(game_state*, int, int);

bool is_space_used(game_state*, vec2i);

#endif
