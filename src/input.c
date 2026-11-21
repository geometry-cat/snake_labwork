#include "game_state.h"
#include <raylib.h>

void handle_input(game_state *gs) {
    if (IsKeyPressed(KEY_P)) {
        gs->paused = !gs->paused; // cycle paused state
    }
    if (IsKeyPressed(KEY_F5)) {
        gs->display_debug_info = !gs->display_debug_info; // same idea here
    }
}
