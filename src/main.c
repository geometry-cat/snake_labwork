#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <stdbool.h>
#include <time.h>
#include <assert.h>

#include "input.h"
#include "game_state.h"
#include "gui.h"

int main(void) {
    srand((unsigned int)time(NULL));

    game_state gs;

    options *opt = &gs.options;
    screen_size *sc = &gs.screen_size;
    player *plr = &gs.player;

    bool is_drawing = false;

    // Grid size in cells.
    opt->grid_width = 8;
    opt->grid_height = 6;

    // Size of one cell in pixels.
    opt->cell_size = 120;

    // Screen size in pixels.
    sc->width = opt->grid_width * opt->cell_size;
    sc->height = opt->grid_height * opt->cell_size;

    gs.paused = false;
    gs.display_debug_info = false;

    plr->head_pos = get_random_position_on_board(opt->grid_width, opt->grid_height);
    plr->move_direction = (vec2i){0, 0};
    plr->prev_move_direction = (vec2i){0, 0};

    plr->snake_size = 0;
    opt->time_per_move = 0.25f;

    plr->snake_timer = (Vector2){0.0f, opt->time_per_move};  // x is time passed, y is time per move
    plr->snake_body = NULL;

    gs.move_buffer_sz = 0;
    gs.move_buffer_cap = 16;
    gs.move_buffer = NULL;

    // Allocate size for the maximum possible amount of segments
    plr->snake_body = malloc(opt->grid_height * opt->grid_width * sizeof(vec2i));
    if (plr->snake_body == NULL) {
        fprintf(stderr, "ERROR: Couldn't allocate memory for the snake body!\n");
        goto cleanup;
    }

    gs.move_buffer = malloc(gs.move_buffer_cap * sizeof(enum Move));
    if (gs.move_buffer == NULL) {
        fprintf(stderr, "ERROR: Couldn't allocate memory for the move buffer!\n");
        goto cleanup;
    }

    gs.apple_pos = (vec2i){-1, -1};
    gs.apple_pos = get_random_free_position_on_board(&gs, opt->grid_width, opt->grid_height);

    InitWindow(sc->width, sc->height, "Snake");
    SetTargetFPS(60);

    // Initializes buttons

    gui_button *b = malloc(3 * sizeof(gui_button));

    b[0] = (gui_button){
        generate_rectangle(*sc, 4, 3),
        GRAY,
        "change speed",
        b0_job
    };
    b[1] = (gui_button){
        generate_rectangle(*sc, 4, 2),
        GRAY,
        "change size",
        b1_job
    };
    b[2] = (gui_button){
        generate_rectangle(*sc, 4, 1.5f),
        GRAY,
        "restart",
        b2_job
    };

    // Makes texture for the square grid.
    RenderTexture2D grid_outline = LoadRenderTexture(sc->width, sc->height);
    BeginTextureMode(grid_outline);
        ClearBackground(BLANK);
        for (int y = 0; y < sc->height; y += opt->cell_size) {
            for (int x = 0; x < sc->width; x += opt->cell_size) {
                DrawRectangleLines(x, y, opt->cell_size, opt->cell_size, LIGHTGRAY);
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
            if (plr->snake_timer.x >= plr->snake_timer.y) {
                perform_next_move(&gs);

                // Move the body with the head of the snake
                for (int i = 1; i < plr->snake_size; i++) {
                    plr->snake_body[i-1] = plr->snake_body[i];
                }
                if (plr->snake_size >= 1) {
                    plr->snake_body[plr->snake_size-1] = plr->head_pos;
                }

                plr->head_pos.x += plr->move_direction.x;
                plr->head_pos.y += plr->move_direction.y;

                plr->snake_timer.x = 0.0f;
                plr->prev_move_direction = plr->move_direction;
            }
            else {
                plr->snake_timer.x += dt;
            }

            // Check if the snek head is out of bounds or not
            if (plr->head_pos.x < 0
                || plr->head_pos.y < 0
                || plr->head_pos.x >= opt->grid_width
                || plr->head_pos.y >= opt->grid_height) {
                printf("YOU WENT OUTSIDE THE BOUNDS, YOU DOOFUS!!!\n");
                goto cleanup;  // Maybe just break?
            }
            
            // Check for collision with own body

            bool ran_into_own_body = false;
            for (int i = 1; i < plr->snake_size; i++) {
                if (vec2i_eq(plr->snake_body[i], plr->head_pos)) {
                    ran_into_own_body = true;
                }
            }
            
            if (ran_into_own_body) {
                printf("YOU LOST!!! YOU RAN INTO YOURSELF! HOW UNFORTUNATE!\n");
                goto cleanup;  // Maybe just break?
            }

            // Check if the snake head ate the apple and act accordingly
            if (vec2i_eq(plr->head_pos, gs.apple_pos)) {
                if (plr->snake_size >= opt->grid_width * opt->grid_height) {
                    fprintf(stderr, "ERROR: Program tried to access the snake_body array out of bounds!\n");
                    goto cleanup;
                }
                for (int i = plr->snake_size; i >= 1; i--) {
                    plr->snake_body[i] = plr->snake_body[i-1];
                }
                plr->snake_body[0] = plr->head_pos;
                plr->snake_size++;

                if (plr->snake_size == opt->grid_height * opt->grid_width) {
                    printf("YAAAY YOU WON!!!! WIN SCREEN NOT IMPLEMENTED YET THOUGH!!! BUT GOOD JOB EITHER WAY!!!\n");
                    printf("PS: If the game hadn't exited now, you would've been stuck in an infinite loop! YAAAAY!!!\n");
                    goto cleanup;
                }

                gs.apple_pos = (vec2i){-1, -1};
                gs.apple_pos = get_random_free_position_on_board(&gs, opt->grid_width, opt->grid_height);
            }
        }
        
        // Draw graphics
        BeginDrawing();
        is_drawing = true;
            ClearBackground(RAYWHITE);
            DrawTexture(grid_outline.texture, 0, 0, WHITE);
	    
            // Snake body
            for (int i = 0; i < plr->snake_size; i++) {
                DrawRectangle(plr->snake_body[i].x * opt->cell_size, plr->snake_body[i].y * opt->cell_size,
                          opt->cell_size, opt->cell_size, DARKGREEN);
            }
            // Snake head
            DrawRectangle(plr->head_pos.x * opt->cell_size, plr->head_pos.y * opt->cell_size,
                         opt->cell_size, opt->cell_size, BLACK);
            // Apple
            DrawRectangle(gs.apple_pos.x * opt->cell_size, gs.apple_pos.y * opt->cell_size,
                          opt->cell_size, opt->cell_size, RED);
	    
            // Display debug data
            if (gs.display_debug_info) {
                int fps = GetFPS();
                DrawText(TextFormat("FPS: %i", fps), 10, 10, 20, GRAY);
                DrawText(TextFormat("Snake size: %i", plr->snake_size), 10, 35, 20, GRAY);
                DrawText("Press 'p' to pause", 10, 60, 20, GRAY);
            }
            else {
                DrawText("Press F5 to display extra info", 10, 10, 20, GRAY);
            }
            
            // Display whether the game is paused
            if (gs.paused) {
                int font_size = 140;
                int text_width = MeasureText("PAUSED", font_size);
                DrawRectangle(0, 0, sc->width, sc->height, (Color){255,255,255,128});
                DrawText("PAUSED",
                         (sc->width - text_width) / 2,
                         (sc->height - font_size) / 12,
                         font_size,
                         BLACK);
                draw_button(b[0]);
                draw_button(b[1]);
                draw_button(b[2]);
                if (is_pointed_at(b[0]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    b[0].do_job(&gs);
                }
                if (is_pointed_at(b[1]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    b[1].do_job(&gs);

                    vec2i *temp = realloc(plr->snake_body, opt->grid_height * opt->grid_width * sizeof(vec2i));
                    if (temp == NULL) {
                        free(temp);
                        fprintf(stderr, "ERROR: realloc failed to allocate memory.\n");
                        goto cleanup;
                    }
                    plr->snake_body = temp;

                    b[0].rectangle = generate_rectangle(*sc, 4, 3);
                    b[1].rectangle = generate_rectangle(*sc, 4, 2);
                    b[2].rectangle = generate_rectangle(*sc, 4, 1.5f);

                    UnloadRenderTexture(grid_outline);
                    grid_outline = LoadRenderTexture(sc->width, sc->height);
                    BeginTextureMode(grid_outline);
                        ClearBackground(BLANK);
                        for (int y = 0; y < sc->height; y += opt->cell_size) {
                            for (int x = 0; x < sc->width; x += opt->cell_size) {
                                DrawRectangleLines(x, y, opt->cell_size, opt->cell_size, LIGHTGRAY);
                            }
                        }
                    EndTextureMode();
                }
                if (is_pointed_at(b[2]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    b[2].do_job(&gs);

                    b[0].rectangle = generate_rectangle(*sc, 4, 3);
                    b[1].rectangle = generate_rectangle(*sc, 4, 2);
                    b[2].rectangle = generate_rectangle(*sc, 4, 1.5f);

                    UnloadRenderTexture(grid_outline);
                    grid_outline = LoadRenderTexture(sc->width, sc->height);
                    BeginTextureMode(grid_outline);
                    ClearBackground(BLANK);
                        for (int y = 0; y < sc->height; y += opt->cell_size) {
                            for (int x = 0; x < sc->width; x += opt->cell_size) {
                                DrawRectangleLines(x, y, opt->cell_size, opt->cell_size, LIGHTGRAY);
                            }
                        }
                    EndTextureMode();
                }
            }
        EndDrawing();
        is_drawing = false;
    }

cleanup:
    assert(!is_drawing);

    free(gs.move_buffer);
    free(plr->snake_body);

    UnloadRenderTexture(grid_outline);
    CloseWindow();

    return 0;
}
