#include "input.h"

#include <stdio.h>
#include <raylib.h>

#include "game_state.h"

int add_move_to_buffer(game_state *gs, enum Move m) {
    if (gs->move_buffer_sz >= gs->move_buffer_cap) {
        fprintf(stderr, "Warning: move buffer is full!\n");
        return 1;
    }

    gs->move_buffer[gs->move_buffer_sz] = m;
    gs->move_buffer_sz++;
    return 0;
}

void handle_input(game_state *gs) {
    if (IsKeyPressed(KEY_P)) {
        gs->paused = !gs->paused; // cycle paused state
    }
    if (IsKeyPressed(KEY_F5)) {
        gs->display_debug_info = !gs->display_debug_info; // same idea here
    }

    if (!gs->paused) {
        if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
            add_move_to_buffer(gs, UP);
        }
        else if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
            add_move_to_buffer(gs, DOWN);
        }
        else if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
            add_move_to_buffer(gs, LEFT);
        }
        else if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
            add_move_to_buffer(gs, RIGHT);
        }
    }
}

void perform_next_move(game_state *gs) {
    vec2i next_move_direction = gs->player.move_direction;

    for (int i = 0; i < gs->move_buffer_sz; i++) {
        switch (gs->move_buffer[i]) {
            case UP:
                next_move_direction = (vec2i){0, -1};
                break;
            case DOWN:
                next_move_direction = (vec2i){0, 1};
                break;
            case LEFT:
                next_move_direction = (vec2i){-1, 0};
                break;
            case RIGHT:
                next_move_direction = (vec2i){1, 0};
                break;
            default:
                break;
        }
    }

    // "Empties" the buffer
    gs->move_buffer_sz = 0;

    // Disallow 180 degree turns
    if (!((next_move_direction.x != 0 && next_move_direction.x == -gs->player.prev_move_direction.x)
        || (next_move_direction.y != 0 && next_move_direction.y == -gs->player.prev_move_direction.y))
        || vec2i_eq(gs->player.prev_move_direction, (vec2i){0, 0})) {
        gs->player.move_direction = next_move_direction;
    }
}
