#include "game_state.h"
#include <raylib.h>

void handle_input(game_state *gs) {
    if (IsKeyPressed(KEY_P)) {
        gs->paused = !gs->paused; // cycle paused state
    }
    if (IsKeyPressed(KEY_F5)) {
        gs->display_debug_info = !gs->display_debug_info; // same idea here
    }

    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        gs->move_direction = (vec2i){0, -1};
    }
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        gs->move_direction = (vec2i){0, 1};
    }
    if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
        gs->move_direction = (vec2i){-1, 0};
    }
    if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
        gs->move_direction = (vec2i){1, 0};
    }
}
