#include "raylib.h"

int main(void) {
    InitWindow(800, 500, "Lesson 1");
    SetTargetFPS(60);

    // Define colors once, before the loop
    Color dodgerBlue = {30, 144, 255, 255};
    Color darkHeader = {30, 30, 40, 255};
    Color shopRed = {220, 20, 60, 255};
    Color seeThrough = {255, 0, 0, 100};

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangle(120, 130, 200, 80, dodgerBlue);
        DrawRectangle(0, 0, 800, 50, darkHeader);
        DrawCircle(400, 250, 40, shopRed);

        DrawTriangle((Vector2){100, 100}, (Vector2){50, 200},
                     (Vector2){150, 200}, seeThrough);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
