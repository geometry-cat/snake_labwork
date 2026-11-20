#include <stdio.h>
#include <raylib.h>

int main(void) {

    int game_width = 800;
    int game_height = 800;

    InitWindow(game_width, game_height, "Snake");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        /*
        Here goes the game logic
        */

        BeginDrawing();
            // Here goes the drawing
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
