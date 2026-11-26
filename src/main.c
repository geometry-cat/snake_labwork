#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <stdbool.h>
#include <time.h>
#include <assert.h>

#include "input.h"
#include "game_state.h"

int main(void) {
    srand((unsigned int)time(NULL));

    options opt;

    bool is_drawing = false;

    // Grid size in cells.
    // int grid_width = 32;
    // int grid_height = 24;
    opt.grid_width = 8;
    opt.grid_height = 6;

    // Size of one cell in pixels.
    // int cell_size = 30;
    opt.cell_size = 120;

    // Screen size in pixels.
    int screen_width = opt.grid_width * opt.cell_size;
    int screen_height = opt.grid_height * opt.cell_size;

    game_state gs;

    gs.paused = false;
    gs.display_debug_info = false;

    gs.head_pos = get_random_position_on_board(opt.grid_width, opt.grid_height);
    gs.move_direction = (vec2i){0, 0};
    gs.prev_move_direction = (vec2i){0, 0};

    gs.snake_size = 0;
    opt.time_per_move = 0.25f;

    gs.snake_timer = (Vector2){0.0f, opt.time_per_move};  // x is time passed, y is time per move
    gs.snake_body = NULL;

    gs.move_buffer_sz = 0;
    gs.move_buffer_cap = 16;
    gs.move_buffer = NULL;

    // Allocate size for the maximum possible amount of segments
    gs.snake_body = malloc(opt.grid_height * opt.grid_width * sizeof(vec2i));
    if (gs.snake_body == NULL) {
        fprintf(stderr, "ERROR: Couldn't allocate memory for the snake body!\n");
        goto cleanup;
    }

    gs.move_buffer = malloc(gs.move_buffer_cap * sizeof(enum Move));
    if (gs.move_buffer == NULL) {
        fprintf(stderr, "ERROR: Couldn't allocate memory for the move buffer!\n");
        goto cleanup;
    }

    gs.apple_pos = (vec2i){-1, -1};
    gs.apple_pos = get_random_free_position_on_board(&gs, opt.grid_width, opt.grid_height);

    InitWindow(screen_width, screen_height, "Snake");
    SetTargetFPS(60);

    // Makes texture for the square grid.
    RenderTexture2D grid_outline = LoadRenderTexture(screen_width, screen_height);
    BeginTextureMode(grid_outline);
        for (int y = 0; y < screen_height; y += opt.cell_size) {
            for (int x = 0; x < screen_width; x += opt.cell_size) {
                DrawRectangleLines(x, y, opt.cell_size, opt.cell_size, LIGHTGRAY);
            }
        }
    EndTextureMode();

    // Main game loop
    while (!WindowShouldClose()) {
        float dt = GetFrameTime(); // delta time
        
        // Handle input
        handle_input(&gs);
	
        // Game logic (only ran if the player hasn't paused)
        if (!gs.paused) {
            // Snek movement
            if (gs.snake_timer.x >= gs.snake_timer.y) {
                perform_next_move(&gs);

                // Move the body with the head of the snake
                for (int i = 1; i < gs.snake_size; i++) {
                    gs.snake_body[i-1] = gs.snake_body[i];
                }
                if (gs.snake_size >= 1) {
                    gs.snake_body[gs.snake_size-1] = gs.head_pos;
                }

                gs.head_pos.x += gs.move_direction.x;
                gs.head_pos.y += gs.move_direction.y;

                gs.snake_timer.x = 0.0f;
                gs.prev_move_direction = gs.move_direction;
            }
            else {
                gs.snake_timer.x += dt;
            }

            // Check if the snek head is out of bounds or not
            if (gs.head_pos.x < 0
                || gs.head_pos.y < 0
                || gs.head_pos.x >= opt.grid_width
                || gs.head_pos.y >= opt.grid_height) {
                printf("YOU WENT OUTSIDE THE BOUNDS, YOU DOOFUS!!!\n");
                goto cleanup;  // Maybe just break?
            }
            
            // Check for collision with own body

            bool ran_into_own_body = false;
            for (int i = 1; i < gs.snake_size; i++) {
                if (vec2i_eq(gs.snake_body[i], gs.head_pos)) {
                    ran_into_own_body = true;
                }
            }
            
            if (ran_into_own_body) {
                printf("YOU LOST!!! YOU RAN INTO YOURSELF! HOW UNFORTUNATE!\n");
                goto cleanup;  // Maybe just break?
            }

            // Check if the snake head ate the apple and act accordingly
            if (vec2i_eq(gs.head_pos, gs.apple_pos)) {
                if (gs.snake_size >= opt.grid_width * opt.grid_height) {
                    fprintf(stderr, "ERROR: Program tried to access the snake_body array out of bounds!\n");
                    goto cleanup;
                }
                for (int i = gs.snake_size; i >= 1; i--) {
                    gs.snake_body[i] = gs.snake_body[i-1];
                }
                gs.snake_body[0] = gs.head_pos;
                gs.snake_size++;

                if (gs.snake_size == opt.grid_height * opt.grid_width) {
                    printf("YAAAY YOU WON!!!! WIN SCREEN NOT IMPLEMENTED YET THOUGH!!! BUT GOOD JOB EITHER WAY!!!\n");
                    printf("PS: If the game hadn't exited now, you would've been stuck in an infinite loop! YAAAAY!!!\n");
                    goto cleanup;
                }

                gs.apple_pos = (vec2i){-1, -1};
                gs.apple_pos = get_random_free_position_on_board(&gs, opt.grid_width, opt.grid_height);
            }
        }
        
        // Draw graphics
        BeginDrawing();
        is_drawing = true;
            ClearBackground(RAYWHITE);
            DrawTexture(grid_outline.texture, 0, 0, WHITE);
	    
            // Snake body
            for (int i = 0; i < gs.snake_size; i++) {
                DrawRectangle(gs.snake_body[i].x * opt.cell_size, gs.snake_body[i].y * opt.cell_size,
                          opt.cell_size, opt.cell_size, DARKGREEN);
            }
            // Snake head
            DrawRectangle(gs.head_pos.x * opt.cell_size, gs.head_pos.y * opt.cell_size,
                         opt.cell_size, opt.cell_size, BLACK);
            // Apple
            DrawRectangle(gs.apple_pos.x * opt.cell_size, gs.apple_pos.y * opt.cell_size,
                          opt.cell_size, opt.cell_size, RED);
	    
            // Display debug data
            if (gs.display_debug_info) {
                int fps = GetFPS();
                DrawText(TextFormat("FPS: %i", fps), 10, 10, 20, GRAY);
                DrawText(TextFormat("Snake size: %i", gs.snake_size), 10, 35, 20, GRAY);
                DrawText("Press 'p' to pause", 10, 60, 20, GRAY);
            }
            else {
                DrawText("Press F5 to display extra info", 10, 10, 20, GRAY);
            }
            
            // Display whether the game is paused
            if (gs.paused) {
                int font_size = 140;
                int text_width = MeasureText("PAUSED", font_size);
                DrawRectangle(0, 0, screen_width, screen_height, (Color){255,255,255,128});
                DrawText("PAUSED",
                         (screen_width - text_width) / 2,
                         (screen_height - font_size) / 12,
                         font_size,
                         BLACK);
                DrawRectangle(screen_width / 4,
                              screen_height / 3,
                              screen_width / 2,
                              80,
                              BLACK
                              );
                DrawRectangle(screen_width / 4,
                              screen_height / 2,
                              screen_width / 2,
                              80,
                              BLACK
                              );
                int mouse_x = GetMouseX();
                int mouse_y = GetMouseY();
                if (mouse_x > screen_width / 4 && mouse_x < 3 * screen_width / 4 &&
                    mouse_y > screen_height / 3 && mouse_y < screen_height / 3 + 80
                   ) {
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        opt.time_per_move = 0.1f;
                        gs.snake_timer.y = opt.time_per_move;
                    }
                }
                if (mouse_x > screen_width / 4 && mouse_x < 3 * screen_width / 4 &&
                    mouse_y > screen_height / 2 && mouse_y < screen_height / 2 + 80
                   ) {
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        opt.grid_width++;
                        opt.grid_height++;
                        screen_width += opt.cell_size;
                        screen_height += opt.cell_size;
                        SetWindowSize(screen_width, screen_height);
                    }
                   }
            }
        EndDrawing();
        is_drawing = false;
    }

cleanup:
    assert(!is_drawing);

    free(gs.move_buffer);
    free(gs.snake_body);

    UnloadRenderTexture(grid_outline);
    CloseWindow();

    return 0;
}
