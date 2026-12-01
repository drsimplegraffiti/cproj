#include "raylib.h"
#include <stdio.h> // for sprintf()

// What to understand
//
// Raylib provides several functions to read mouse input:
//   - GetMousePosition()     -> returns a Vector2 with current mouse (x, y)
//   - IsMouseButtonPressed(MOUSE_BUTTON_LEFT)  -> true on the frame the button
//   is clicked
//   - IsMouseButtonDown(MOUSE_BUTTON_LEFT)     -> true while the button is held
//   down
//   - IsMouseButtonReleased(MOUSE_BUTTON_LEFT) -> true on the frame the button
//   is released
//
// Mouse buttons:
//   MOUSE_BUTTON_LEFT, MOUSE_BUTTON_RIGHT, MOUSE_BUTTON_MIDDLE
//
// Key concepts:
//   - Mouse position changes every frame, so read it inside the game loop
//   - Use pressed (not down) for one-shot actions like shooting or clicking a
//   button
//   - Use down for continuous actions like dragging or holding to fire

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 500;

    InitWindow(screenWidth, screenHeight, "Lesson 4 - Mouse Input");
    SetTargetFPS(60);

    // A ball that follows the mouse
    float ballX = 400.0f;
    float ballY = 250.0f;
    float ballRadius = 30.0f;

    // A square that changes color when you click
    Color squareColor = LIGHTGRAY;
    int clickCount = 0;

    while (!WindowShouldClose()) {
        // --- READ MOUSE INPUT ---
        Vector2 mousePos = GetMousePosition();

        // Make the ball follow the mouse smoothly
        ballX = mousePos.x;
        ballY = mousePos.y;

        // Click the left mouse button to change the square color
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            clickCount++;
            if (clickCount % 3 == 1)
                squareColor = RED;
            else if (clickCount % 3 == 2)
                squareColor = GREEN;
            else
                squareColor = BLUE;
        }

        // While holding right mouse button, the square grows
        static float squareSize = 60.0f;
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            squareSize += 0.5f;
            if (squareSize > 200.0f)
                squareSize = 200.0f;
        } else {
            // Shrink back when not holding right click
            if (squareSize > 60.0f)
                squareSize -= 0.5f;
        }

        // --- DRAW ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Lesson 4 - Mouse Input", 10, 10, 20, DARKGRAY);

        // Show current mouse coordinates
        char mouseText[64];
        sprintf(mouseText, "Mouse: (%.0f, %.0f)", mousePos.x, mousePos.y);
        DrawText(mouseText, 10, 40, 20, DARKGRAY);

        // Instructions
        DrawText("Move mouse -> ball follows", 10, 70, 20, DARKGRAY);
        DrawText("Left click -> change square color", 10, 95, 20, DARKGRAY);
        DrawText("Hold right click -> grow square", 10, 120, 20, DARKGRAY);

        // Draw the ball that follows the mouse
        DrawCircle((int)ballX, (int)ballY, (int)ballRadius, ORANGE);

        // Draw the click-reactive square (centered)
        int squareX = screenWidth / 2 - (int)squareSize / 2;
        int squareY = screenHeight / 2 - (int)squareSize / 2;
        DrawRectangle(squareX, squareY, (int)squareSize, (int)squareSize,
                      squareColor);

        // Show click count
        char clickText[32];
        sprintf(clickText, "Clicks: %d", clickCount);
        DrawText(clickText, screenWidth - 150, 10, 20, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// gcc main.c -o app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
