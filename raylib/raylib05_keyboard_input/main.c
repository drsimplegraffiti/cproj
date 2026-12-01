#include "raylib.h"
#include <stdio.h>   // for sprintf()

// What to understand
//
// Raylib keyboard functions:
//   - IsKeyPressed(KEY)   -> true only on the frame the key is first pressed (one-shot)
//   - IsKeyDown(KEY)      -> true every frame while the key is held (continuous)
//   - IsKeyReleased(KEY)  -> true only on the frame the key is released
//
// Common keys:
//   KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT
//   KEY_W, KEY_A, KEY_S, KEY_D
//   KEY_SPACE, KEY_ENTER, KEY_ESCAPE, KEY_R, KEY_Q
//
// Key concepts:
//   - Use IsKeyDown for movement (smooth, continuous)
//   - Use IsKeyPressed for actions (shoot, jump, reset, change color)
//   - Check multiple keys for the same action (W or UP arrow both move up)

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 500;

    InitWindow(screenWidth, screenHeight, "Lesson 5 - Keyboard Input");
    SetTargetFPS(60);

    // Player square
    float playerX = 400.0f;
    float playerY = 250.0f;
    float playerSize = 40.0f;
    float playerSpeed = 5.0f;
    Color playerColor = BLUE;
    int colorIndex = 0;   // 0=BLUE, 1=RED, 2=GREEN, 3=YELLOW
    Color colors[4] = {BLUE, RED, GREEN, YELLOW};

    // Track key states for display
    int moveCount = 0;

    while (!WindowShouldClose()) {
        // --- UPDATE: continuous movement with IsKeyDown ---
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
            playerX -= playerSpeed;
            moveCount++;
        }
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
            playerX += playerSpeed;
            moveCount++;
        }
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
            playerY -= playerSpeed;
            moveCount++;
        }
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
            playerY += playerSpeed;
            moveCount++;
        }

        // Keep player inside window bounds
        if (playerX < 0) playerX = 0;
        if (playerX + playerSize > screenWidth) playerX = screenWidth - playerSize;
        if (playerY < 0) playerY = 0;
        if (playerY + playerSize > screenHeight) playerY = screenHeight - playerSize;

        // --- ONE-SHOT actions with IsKeyPressed ---
        if (IsKeyPressed(KEY_SPACE)) {
            // Change color on each space press
            colorIndex = (colorIndex + 1) % 4;
            playerColor = colors[colorIndex];
        }

        if (IsKeyPressed(KEY_R)) {
            // Reset position
            playerX = 400.0f;
            playerY = 250.0f;
            colorIndex = 0;
            playerColor = BLUE;
        }

        if (IsKeyPressed(KEY_ESCAPE)) {
            // Close window
            break;
        }

        // --- DRAW ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Lesson 5 - Keyboard Input", 10, 10, 20, DARKGRAY);

        // Instructions
        DrawText("Arrow keys / WASD -> Move", 10, 40, 20, DARKGRAY);
        DrawText("Space -> Change color", 10, 65, 20, DARKGRAY);
        DrawText("R -> Reset position", 10, 90, 20, DARKGRAY);
        DrawText("ESC -> Exit", 10, 115, 20, DARKGRAY);

        // Show current position
        char posText[64];
        sprintf(posText, "Position: (%.0f, %.0f)", playerX, playerY);
        DrawText(posText, 10, 145, 20, DARKGRAY);

        // Draw player square
        DrawRectangle((int)playerX, (int)playerY,
                      (int)playerSize, (int)playerSize, playerColor);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// gcc main.c -o app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11