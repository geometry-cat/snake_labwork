#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <stdbool.h>
#include "input.h"

int main(void) {

    // Grid size in cells.
    int grid_width = 32;
    int grid_height = 24;

    // Size of one cell in pixels.
    int cell_size = 30;

    // Screen size in pixels.
    int screen_width = grid_width * cell_size;
    int screen_height = grid_height * cell_size;

    game_state gs;
    gs.paused = false;
    gs.display_debug_info = false;

    gs.head_pos = (vec2i){0, 0};
    gs.move_direction = (vec2i){0, 0};
    Vector2 snake_timer = {0.0f, 0.5f};  // x is time passed, y is time per move

    InitWindow(screen_width, screen_height, "Snake");
    SetTargetFPS(60);

    // Makes texture for the square grid.
    RenderTexture2D grid_outline = LoadRenderTexture(screen_width, screen_height);
    BeginTextureMode(grid_outline);
        for (int y = 0; y < screen_height; y += cell_size) {
            for (int x = 0; x < screen_width; x += cell_size) {
                DrawRectangleLines(x, y, cell_size, cell_size, LIGHTGRAY);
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
            if (snake_timer.x >= snake_timer.y) {
                // PLACEHOLDER MOVEMENT
                gs.head_pos.x += gs.move_direction.x;
                gs.head_pos.y += gs.move_direction.y;
                snake_timer.x = 0.0f;
            }
            else {
                snake_timer.x += dt;
            }
        }
        
        // Draw graphics
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawTexture(grid_outline.texture, 0, 0, WHITE);
	    
            // Draw snake
            // (Only the head for now)
            DrawRectangle(gs.head_pos.x * cell_size, gs.head_pos.y * cell_size,
                          cell_size, cell_size, BLACK);
	    
            // Display debug data
            if (gs.display_debug_info) {
                int fps = GetFPS();
                DrawText(TextFormat("FPS: %i", fps), 10, 10, 20, GRAY);
                DrawText("Press 'p' to pause", 10, 35, 20, GRAY);
            }
            else {
                DrawText("Press F5 to display extra info", 10, 10, 20, GRAY);
            }
            
            // Display whether the game is paused
            if (gs.paused) {
                int font_size = 160;
                int text_width = MeasureText("PAUSED", font_size);
                DrawText("PAUSED",
                         (screen_width - text_width) / 2,
                         (screen_height - font_size) / 2,
                         font_size,
                         BLACK);
            }
        EndDrawing();
    }

    UnloadRenderTexture(grid_outline);
    CloseWindow();

    return 0;
}
