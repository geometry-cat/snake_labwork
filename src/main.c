#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

int main(void) {

    // Grid size in cells.
    int grid_width = 32;
    int grid_height = 24;

    // Size of one cell in pixels.
    int cell_size = 30;

    // Screen size in pixels.
    int screen_width = grid_width * cell_size;
    int screen_height = grid_height * cell_size;

    InitWindow(screen_width, screen_height, "Snake");
    SetTargetFPS(60);

    // Makes texture for the square grid.
    RenderTexture2D grid_outline = LoadRenderTexture(screen_width, screen_height);
    BeginTextureMode(grid_outline);
        for (int y = 0; y < screen_height; y += cell_size) {
            for (int x = 0; x < screen_width; x += cell_size) {
                DrawRectangleLines(x, y, cell_size, cell_size, BLACK);
            }
        }
    EndTextureMode();

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawTexture(grid_outline.texture, 0, 0, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(grid_outline);
    CloseWindow();

    return 0;
}
