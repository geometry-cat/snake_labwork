#include "game_state.h"
#include <raylib.h>

void handle_input(game_state *gs) {
    if (IsKeyPressed(KEY_P)) {
        gs->paused = !gs->paused; // cycle paused state
    }
    if (IsKeyPressed(KEY_F5)) {
        gs->display_debug_info = !gs->display_debug_info; // same idea here
    }

    vec2i next_move_direction = gs->move_direction;
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        next_move_direction = (vec2i){0, -1};
    }
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        next_move_direction = (vec2i){0, 1};
    }
    if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
        next_move_direction = (vec2i){-1, 0};
    }
    if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
        next_move_direction = (vec2i){1, 0};
    }
    
    // Disallow 180 degree turns
    if (!((next_move_direction.x != 0 && next_move_direction.x == -gs->prev_move_direction.x)
          || (next_move_direction.y != 0 && next_move_direction.y == -gs->prev_move_direction.y))
        || vec2i_eq(gs->prev_move_direction, (vec2i){0, 0})) {
        gs->move_direction = next_move_direction;
    }
}
