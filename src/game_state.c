#include "game_state.h"

#include <stdlib.h>

bool vec2i_eq(vec2i a, vec2i b) {
    return a.x == b.x && a.y == b.y;
}

void set_random_head_direction(game_state *gs) {
    vec2i directions[4] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    gs->player.head_pos = directions[rand() % 4];
}

vec2i get_random_position_on_board(int w, int h) {
    return (vec2i){rand() % w, rand() % h};
}

vec2i get_random_free_position_on_board(game_state *gs, int w, int h) {
    vec2i pos = get_random_position_on_board(w, h);

    while(is_space_used(gs, pos)) {
        pos = get_random_position_on_board(w, h);
    }

    return pos;
}

bool is_space_used(game_state *gs, vec2i pos) {
    if (vec2i_eq(gs->apple_pos, pos) || vec2i_eq(gs->player.head_pos, pos)) {
        return true;
    }

    for (int i = 0; i < gs->player.snake_size; i++) {
        if (vec2i_eq(gs->player.snake_body[i], pos)) {
            return true;
        }
    }

    return false;
}
