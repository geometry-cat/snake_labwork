#include "gui.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Rectangle generate_rectangle(screen_size sc, float x_ratio, float y_ratio) {
    return (Rectangle){
        (float)sc.width / x_ratio,
        (float)sc.height / y_ratio,
        (float)sc.width / 2,
        (float)sc.height / 10
    };
}

void draw_button(gui_button btn) {
    DrawRectangleRec(btn.rectangle, btn.color);
    int font_size = 40;
    int text_width = MeasureText(btn.text, font_size);
    DrawText(btn.text,
         (int)btn.rectangle.x + ((int)btn.rectangle.width - text_width) / 2,
         (int)btn.rectangle.y + ((int)btn.rectangle.height - font_size) / 2,
         font_size,
         BLACK);
}

bool is_pointed_at(gui_button btn) {
    int mouse_x = GetMouseX();
    int mouse_y = GetMouseY();
    if (mouse_x > (int)btn.rectangle.x &&
        mouse_x < (int)btn.rectangle.x + (int)btn.rectangle.width &&
        mouse_y > (int)btn.rectangle.y &&
        mouse_y < (int)btn.rectangle.y + (int)btn.rectangle.height
        ) {
        return true;
    }
    return false;
}

void grid_outline_render(game_state *gs, RenderTexture2D *grid_outline) {
    UnloadRenderTexture(*grid_outline);
    *grid_outline = LoadRenderTexture(gs->screen_size.width, gs->screen_size.height);
    BeginTextureMode(*grid_outline);
    ClearBackground(BLANK);
    for (int y = 0; y < gs->screen_size.height; y += gs->options.cell_size) {
        for (int x = 0; x < gs->screen_size.width; x += gs->options.cell_size) {
            DrawRectangleLines(x, y, gs->options.cell_size, gs->options.cell_size, LIGHTGRAY);
        }
    }
    EndTextureMode();
}

void change_speed(game_state *gs) {
    gs->options.time_per_move = 0.20f;
    gs->player.snake_timer.y = gs->options.time_per_move;
}

void change_grid_size(game_state *gs) {
    gs->options.grid_width++;
    gs->options.grid_height++;
    gs->screen_size.width += gs->options.cell_size;
    gs->screen_size.height += gs->options.cell_size;
    SetWindowSize(gs->screen_size.width, gs->screen_size.height);

    vec2i *temp = realloc(gs->player.snake_body, gs->options.grid_height * gs->options.grid_width * sizeof(vec2i));
    if (temp == NULL) {
        free(temp);
        fprintf(stderr, "ERROR: realloc failed to allocate memory.\n");
        free(gs->move_buffer);
        free(gs->player.snake_body);
    }
    gs->player.snake_body = temp;
}

void restart(game_state *gs) {
    int temp_highest_score =  gs->highest_score;

    memset(gs, 0, sizeof(game_state));

    gs->options.grid_width = 8;
    gs->options.grid_height = 6;

    // Size of one cell in pixels.
    gs->options.cell_size = 120;

    // Screen size in pixels.
    gs->screen_size.width = gs->options.grid_width * gs->options.cell_size;
    gs->screen_size.height = gs->options.grid_height * gs->options.cell_size;

    SetWindowSize(gs->screen_size.width, gs->screen_size.height);

    vec2i *temp = realloc(gs->player.snake_body, gs->options.grid_height * gs->options.grid_width * sizeof(vec2i));
    if (temp == NULL) {
        free(temp);
        fprintf(stderr, "ERROR: realloc failed to allocate memory.\n");
        free(gs->move_buffer);
        free(gs->player.snake_body);
    }
    gs->player.snake_body = temp;

    gs->paused = false;
    gs->display_debug_info = false;

    gs->player.head_pos = get_random_position_on_board(gs->options.grid_width, gs->options.grid_height);
    gs->player.move_direction = (vec2i){0, 0};
    gs->player.prev_move_direction = (vec2i){0, 0};

    gs->highest_score = temp_highest_score;
    gs->player.snake_size = 0;
    gs->options.time_per_move = 0.25f;

    gs->player.snake_timer = (Vector2){0.0f, gs->options.time_per_move};  // x is time passed, y is time per move
    gs->player.snake_body = NULL;

    gs->move_buffer_sz = 0;
    gs->move_buffer_cap = 16;
    gs->move_buffer = NULL;
    
    // Allocate size for the maximum possible amount of segments
    gs->player.snake_body = malloc(gs->options.grid_height * gs->options.grid_width * sizeof(vec2i));
    if (gs->player.snake_body == NULL) {
        fprintf(stderr, "ERROR: Couldn't allocate memory for the snake body!\n");
        free(gs->move_buffer);
        free(gs->player.snake_body);
    }

    gs->move_buffer = malloc(gs->move_buffer_cap * sizeof(enum Move));
    if (gs->move_buffer == NULL) {
        fprintf(stderr, "ERROR: Couldn't allocate memory for the move buffer!\n");
        free(gs->move_buffer);
        free(gs->player.snake_body);
    }

    gs->apple_pos = (vec2i){-1, -1};
    gs->apple_pos = get_random_free_position_on_board(gs, gs->options.grid_width, gs->options.grid_height);

    gs->win_state = 0;
}