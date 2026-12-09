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
    gs.win_state = 0;

    FILE *save = fopen("save.txt", "r");
    if (save != NULL) {
        if (fscanf(save, "%d", &gs.highest_score) == EOF || gs.highest_score < 0) {
            gs.highest_score = 0;
        }
        fclose(save);
    }
    else {
        gs.highest_score = 0;
    }
    
    
    RenderTexture2D grid_outline = {0};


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

    gui_button *b = NULL;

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
    b = malloc(3 * sizeof(gui_button));
    if (b == NULL) {
        fprintf(stderr, "ERROR: Couldn't allocate memory for the button array!\n");
        goto cleanup;
    }
    b[0] = (gui_button){
        generate_rectangle(*sc, 4, 3),
        GRAY,
        "change speed",
        change_speed
    };
    b[1] = (gui_button){
        generate_rectangle(*sc, 4, 2),
        GRAY,
        "change size",
        change_grid_size
    };
    b[2] = (gui_button){
        generate_rectangle(*sc, 4, 1.5f),
        GRAY,
        "restart",
        restart
    };

    // Makes texture for the square grid.
    grid_outline_render(&gs, &grid_outline);

    bool just_launched = true;
    bool changed_size = false;

    // Main game loop
    while (!WindowShouldClose()) {
        float dt = GetFrameTime(); // delta time

        // Handle input
        handle_input(&gs);

        // Game logic (only ran if the player hasn't paused)
        if (!gs.paused && gs.win_state == 0 && !just_launched) {
            bool ran_into_own_body = false;

            // Snek movement
            if (plr->snake_timer.x >= plr->snake_timer.y) {
                perform_next_move(&gs);

                vec2i next_head_pos = plr->head_pos;
                next_head_pos.x += plr->move_direction.x;
                next_head_pos.y += plr->move_direction.y;

                // Check for collision with own body
                for (int i = 1; i < plr->snake_size; i++) {
                    if (vec2i_eq(plr->snake_body[i], next_head_pos)) {
                        ran_into_own_body = true;
                    }
                }

                // Move the body with the head of the snake
                for (int i = 1; i < plr->snake_size; i++) {
                    plr->snake_body[i-1] = plr->snake_body[i];
                }
                if (plr->snake_size >= 1) {
                    plr->snake_body[plr->snake_size-1] = plr->head_pos;
                }

                plr->head_pos = next_head_pos;

                plr->snake_timer.x = 0.0f;
                plr->prev_move_direction = plr->move_direction;

                // Change player speed after reaching score 10.
                if (plr->snake_size == 10) {
                    if (!changed_size) {
                        opt->time_per_move -= 0.05f;
                        plr->snake_timer.y = opt->time_per_move;
                        changed_size = true;
                    }
                }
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
                gs.win_state = -1;

                if (plr->snake_size > gs.highest_score) {
                    gs.highest_score = plr->snake_size;
                    save = fopen("save.txt", "w");
                    if (save != NULL) {
                        fprintf(save, "%d", gs.highest_score);
                        fclose(save);
                    }
                }
                changed_size = false;
            }
            
            if (ran_into_own_body) {
                printf("YOU LOST!!! YOU RAN INTO YOURSELF! HOW UNFORTUNATE!\n");
                gs.win_state = -1;

                if (plr->snake_size > gs.highest_score) {
                    gs.highest_score = plr->snake_size;
                    save = fopen("save.txt", "w");
                    if (save != NULL) {
                        fprintf(save, "%d", gs.highest_score);
                        fclose(save);
                    }
                }
                changed_size = false;
            }

            // Check if the snake head ate the apple and act accordingly
            if (vec2i_eq(plr->head_pos, gs.apple_pos) && gs.win_state == 0) {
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
                    gs.win_state = 1;

                    if (plr->snake_size > gs.highest_score) {
                        gs.highest_score = plr->snake_size;
                        save = fopen("save.txt", "w");
                        if (save != NULL) {
                            fprintf(save, "%d", gs.highest_score);
                            fclose(save);
                        }
                    }
                    changed_size = false;
                }
                else {
                    gs.apple_pos = (vec2i){-1, -1};
                    gs.apple_pos = get_random_free_position_on_board(&gs, opt->grid_width, opt->grid_height);
                }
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
                DrawText(TextFormat("FPS: %i", fps), 10, 75, 20, GRAY);
                DrawText(TextFormat("Snake size: %i", plr->snake_size), 10, 100, 20, GRAY);
                DrawText("Press 'p' to pause", 10, 125, 20, GRAY);
            }
            else {
                char text[31] = "Press F5 to display extra info";
                DrawText("Press F5 to display extra info",
                    sc->width - MeasureText(text, 20) - 10,
                    10, 20, GRAY);
            }
            
            // Display the pause screen and options.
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
                    if (b[0].do_job(&gs)) {
                        goto cleanup;
                    }
                }
                if (is_pointed_at(b[1]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    if (b[1].do_job(&gs)) {
                        goto cleanup;
                    }

                    b[0].rectangle = generate_rectangle(*sc, 4, 3);
                    b[1].rectangle = generate_rectangle(*sc, 4, 2);
                    b[2].rectangle = generate_rectangle(*sc, 4, 1.5f);

                    grid_outline_render(&gs, &grid_outline);
                }
                if (is_pointed_at(b[2]) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    if (b[2].do_job(&gs)) {
                        goto cleanup;
                    }

                    b[0].rectangle = generate_rectangle(*sc, 4, 3);
                    b[1].rectangle = generate_rectangle(*sc, 4, 2);
                    b[2].rectangle = generate_rectangle(*sc, 4, 1.5f);

                    grid_outline_render(&gs, &grid_outline);
                }
            }

            if (just_launched) {
                int font_size1 = 140;
                int font_size2 = 40;
                int text_width1 = MeasureText("SNAKE", font_size1);
                int text_width2 = MeasureText("WASD or arrow keys to move", font_size2);
                DrawRectangle(0, 0, sc->width, sc->height, (Color){255,255,255,128});
                DrawText("SNAKE",
                         (sc->width - text_width1) / 2,
                         (sc->height - font_size1) / 3,
                         font_size1,
                         BLACK);
                DrawText("WASD or arrow keys to move",
                         (sc->width - text_width2) / 2,
                         (sc->height - font_size2) / 2,
                         font_size2,
                         BLACK);
                if (GetKeyPressed()) {
                    just_launched = false;
                }
            }

            if (gs.win_state == -1) {
                int font_size = 140;
                int text_width = MeasureText("GAME OVER", font_size);
                DrawRectangle(0, 0, sc->width, sc->height, (Color){255,255,255,128});
                DrawText("GAME OVER",
                         (sc->width - text_width) / 2,
                         (sc->height - font_size) / 2,
                         font_size,
                         BLACK);
                if (GetKeyPressed() && restart(&gs)) {
                    goto cleanup;
                }
            }

            if (gs.win_state == 1) {
                int font_size = 140;
                int text_width = MeasureText("YOU WIN", font_size);
                DrawRectangle(0, 0, sc->width, sc->height, (Color){255,255,255,128});
                DrawText("YOU WIN",
                         (sc->width - text_width) / 2,
                         (sc->height - font_size) / 2,
                         font_size,
                         BLACK);
                if (GetKeyPressed() && restart(&gs)) {
                    goto cleanup;
                }
            }

            DrawText(TextFormat("Score: %i", plr->snake_size), 10, 10, 40, GRAY);
            DrawText(TextFormat("Highest score: %i", gs.highest_score), 10, 50, 20, GRAY);
        EndDrawing();
        is_drawing = false;
    }

cleanup:
    assert(!is_drawing);

    free(b);
    free(gs.move_buffer);
    free(plr->snake_body);

    UnloadRenderTexture(grid_outline);
    CloseWindow();

    return 0;
}
