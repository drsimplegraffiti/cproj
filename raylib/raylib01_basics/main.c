#include "raylib.h"
// What to understand
//
// Coordinates: (0, 0) is the top-left corner. X grows to the right, Y grows
// downward. This surprises most beginners. Order matters: things drawn later
// appear on top of things drawn earlier. Colors: built-in ones like RED, BLUE,
// GREEN, LIGHTGRAY, or your own with (Color){ 30, 144, 255, 255 } (red, green,
// blue, alpha from 0 to 255). Everything inside BeginDrawing() / EndDrawing()
// is redrawn every frame

int main(void) {

    // InitWindow(width, height, title);
    InitWindow(800, 500, "Lesson 1");
    SetTargetFPS(60); // Caps the game loop to 60 frames per second.
    Color dodgerBlue = {30, 144, 255, 255}; // declare before the loop

    // the while loop is the Game Loop
    while (!WindowShouldClose()) {
        BeginDrawing();

        // Fills the whole screen with one color(clears the previous frame)
        ClearBackground(RAYWHITE);
        // ClearBackground(BLACK);

        DrawRectangle(0, 10, 200, 80, RED);

        DrawRectangle(100, 100, 50, 50, GOLD);
        DrawRectangle(50, 50, 200, 80, BLUE); // x, y, width, height, color

        // my own color
        DrawRectangle(120, 130, 200, 80, (Color){3, 144, 255, 255});

        // Draws a filled circle.
        DrawCircle(400, 250, 40, RED); // centerX, centerY, radius, color
        DrawLine(50, 400, 750, 400, DARKGRAY); // x1, y1, x2, y2, color
        DrawText("Inventory App", 60, 75, 24,
                 WHITE); // text, x, y, fontSize, color

        // DrawRectangle(50, 50, 200, 80, dodgerBlue);
        // DrawCircle(400, 250, 40, dodgerBlue);

        // Finishes the frame and shows it on screen.
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// gcc main.c -o app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

// If compilation fails, install raylib development headers:
// sudo apt install libraylib-dev

// 4. Visual Layout (ASCII Diagram)
//
// (0,0) top-left                                          (800,0) top-
// right
// +------------------------------------------------------------------+
// |                                                                  |
// |   +----------------+                                             |
// |   |                |  Blue Rectangle                            |
// |   |                |  (50, 50, 200x80)                          |
// |   +----------------+                                             |
// |                                                                  |
// |                    "Inventory App"  (60, 75)                     |
// |                                                                  |
// |                      Red Circle                                  |   ▄
// |                         (400, 250, r=40)                         |   █
// |                                                                  |   █
// |   -------------------------------------------------------------- |   █
// |   Dark Gray Line  (50, 400) → (750, 400)                         |   █
// |                                                                  |
// +------------------------------------------------------------------+
// (0,500) bottom-left                                      (800,500)
// bottom-right
//
