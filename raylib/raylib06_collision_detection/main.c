#include "raylib.h"
#include <stdio.h>   // for sprintf()

// What to understand
//
// Raylib collision functions:
//   - CheckCollisionRecs(rec1, rec2)      -> true if two rectangles overlap
//   - CheckCollisionCircleRec(circle, radius, rec) -> true if circle overlaps rect
//   - CheckCollisionCircles(c1, r1, c2, r2) -> true if two circles overlap
//   - GetCollisionRec(rec1, rec2)         -> returns the overlapping rectangle
//
// Key concepts:
//   - Rectangles are {x, y, width, height}
//   - Circles are {centerX, centerY, radius}
//   - Collision is checked every frame inside the game loop
//   - When collision is detected, you can change colors, stop movement, score points, etc.

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 500;

    InitWindow(screenWidth, screenHeight, "Lesson 6 - Collision Detection");
    SetTargetFPS(60);

    // Player rectangle (moves with keyboard)
    Rectangle player = {350, 230, 60, 60};
    float playerSpeed = 5.0f;
    Color playerColor = BLUE;

    // Target rectangle (moves automatically, bounces off edges)
    Rectangle target = {500, 150, 80, 50};
    float targetDX = 3.0f;
    float targetDY = 2.0f;
    Color targetColor = RED;

    // Circle obstacle
    Vector2 circlePos = {200, 400};
    float circleRadius = 30.0f;
    Color circleColor = GOLD;

    int collisionCount = 0;

    while (!WindowShouldClose()) {
        // --- UPDATE player with keyboard ---
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) player.x -= playerSpeed;
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) player.x += playerSpeed;
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) player.y -= playerSpeed;
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) player.y += playerSpeed;

        // Keep player in bounds
        if (player.x < 0) player.x = 0;
        if (player.x + player.width > screenWidth) player.x = screenWidth - player.width;
        if (player.y < 0) player.y = 0;
        if (player.y + player.height > screenHeight) player.y = screenHeight - player.height;

        // --- UPDATE target (auto movement + bounce) ---
        target.x += targetDX;
        target.y += targetDY;

        if (target.x < 0 || target.x + target.width > screenWidth) targetDX = -targetDX;
        if (target.y < 0 || target.y + target.height > screenHeight) targetDY = -targetDY;

        // --- COLLISION DETECTION ---
        bool playerHitTarget = CheckCollisionRecs(player, target);
        Rectangle playerRec = {player.x, player.y, player.width, player.height};
        bool playerHitCircle = CheckCollisionCircleRec(circlePos, circleRadius, playerRec);

        // Change colors when colliding
        if (playerHitTarget) {
            playerColor = GREEN;
            targetColor = GREEN;
            collisionCount++;
        } else {
            playerColor = BLUE;
            targetColor = RED;
        }

        if (playerHitCircle) {
            circleColor = GREEN;
        } else {
            circleColor = GOLD;
        }

        // --- DRAW ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Lesson 6 - Collision Detection", 10, 10, 20, DARKGRAY);

        DrawText("WASD / Arrows -> Move blue square", 10, 40, 20, DARKGRAY);
        DrawText("Green = colliding", 10, 65, 20, DARKGRAY);

        // Draw player
        DrawRectangleRec(player, playerColor);

        // Draw target
        DrawRectangleRec(target, targetColor);

        // Draw circle obstacle
        DrawCircleV(circlePos, circleRadius, circleColor);

        // Collision status
        char statusText[64];
        if (playerHitTarget || playerHitCircle) {
            sprintf(statusText, "COLLIDING! (total: %d)", collisionCount);
            DrawText(statusText, screenWidth / 2 - 120, 10, 24, RED);
        } else {
            DrawText("No collision", screenWidth / 2 - 60, 10, 24, DARKGRAY);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// gcc main.c -o app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11