#include "raylib.h"
#include <stdio.h>   // for sprintf()
#include <stdbool.h> // for bool, true, false

// What to understand
//
// This is a complete Pong-style game combining everything learned:
//   - Window, game loop, drawing
//   - Keyboard input for player paddle
//   - AI opponent that follows the ball
//   - Ball movement with velocity, wall bouncing, paddle bouncing
//   - Score tracking, win condition, reset
//   - Collision detection between ball and paddles/walls
//
// Key concepts:
//   - Game state: playing, game over, showing winner
//   - Ball resets to center after a point is scored
//   - Ball speed increases slightly each hit to make it harder
//   - Draw score and winner text each frame

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 500;

    InitWindow(screenWidth, screenHeight, "Lesson 8 - Pong Game");
    SetTargetFPS(60);

    // --- Game objects ---
    Rectangle playerPaddle = {20, screenHeight / 2 - 40, 15, 80};
    float playerSpeed = 6.0f;
    Rectangle aiPaddle = {screenWidth - 35, screenHeight / 2 - 40, 15, 80};
    float aiSpeed = 4.0f;
    Vector2 ballPos = {screenWidth / 2.0f, screenHeight / 2.0f};
    Vector2 ballVel = {5.0f, 4.0f};
    float ballRadius = 6.0f;
    int playerScore = 0;
    int aiScore = 0;
    const int winningScore = 5;
    bool gameOver = false;
    bool playerWon = false;

    while (!WindowShouldClose()) {
        if (!gameOver) {
            // --- UPDATE ---
            if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
                playerPaddle.y -= playerSpeed;
            }
            if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
                playerPaddle.y += playerSpeed;
            }
            if (playerPaddle.y < 0) playerPaddle.y = 0;
            if (playerPaddle.y + playerPaddle.height > screenHeight) {
                playerPaddle.y = screenHeight - playerPaddle.height;
            }
            float aiCenter = aiPaddle.y + aiPaddle.height / 2.0f;
            if (aiCenter < ballPos.y - 10) {
                aiPaddle.y += aiSpeed;
            } else if (aiCenter > ballPos.y + 10) {
                aiPaddle.y -= aiSpeed;
            }
            if (aiPaddle.y < 0) aiPaddle.y = 0;
            if (aiPaddle.y + aiPaddle.height > screenHeight) {
                aiPaddle.y = screenHeight - aiPaddle.height;
            }
            ballPos.x += ballVel.x;
            ballPos.y += ballVel.y;
            if (ballPos.y - ballRadius < 0) {
                ballPos.y = ballRadius;
                ballVel.y = -ballVel.y;
            }
            if (ballPos.y + ballRadius > screenHeight) {
                ballPos.y = screenHeight - ballRadius;
                ballVel.y = -ballVel.y;
            }
            if (CheckCollisionCircleRec(ballPos, ballRadius, playerPaddle)) {
                ballPos.x = playerPaddle.x + playerPaddle.width + ballRadius;
                ballVel.x = -ballVel.x;
                ballVel.x *= 1.05f;
                ballVel.y *= 1.05f;
            }
            if (CheckCollisionCircleRec(ballPos, ballRadius, aiPaddle)) {
                ballPos.x = aiPaddle.x - ballRadius;
                ballVel.x = -ballVel.x;
                ballVel.x *= 1.05f;
                ballVel.y *= 1.05f;
            }
            if (ballPos.x < 0) {
                aiScore++;
                ballPos = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
                ballVel = (Vector2){5.0f, 4.0f};
            }
            if (ballPos.x > screenWidth) {
                playerScore++;
                ballPos = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
                ballVel = (Vector2){-5.0f, -4.0f};
            }
            if (playerScore >= winningScore) {
                gameOver = true;
                playerWon = true;
            } else if (aiScore >= winningScore) {
                gameOver = true;
                playerWon = false;
            }
        } else {
            if (IsKeyPressed(KEY_R)) {
                playerScore = 0;
                aiScore = 0;
                ballPos = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
                ballVel = (Vector2){5.0f, 4.0f};
                gameOver = false;
                playerWon = false;
            }
        }

        // --- DRAW ---
        BeginDrawing();
        ClearBackground(BLACK);
        DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, DARKGRAY);
        DrawRectangleRec(playerPaddle, WHITE);
        DrawRectangleRec(aiPaddle, WHITE);
        DrawCircleV(ballPos, ballRadius, WHITE);
        char scoreText[16];
        sprintf(scoreText, "%d", playerScore);
        DrawText(scoreText, screenWidth / 2 - 60, 20, 40, WHITE);
        sprintf(scoreText, "%d", aiScore);
        DrawText(scoreText, screenWidth / 2 + 40, 20, 40, WHITE);
        DrawText("W / S -> Move paddle", 20, 440, 20, GRAY);
        if (gameOver) {
            DrawText("GAME OVER", screenWidth / 2 - 80, screenHeight / 2 - 40, 30, RED);
            if (playerWon) {
                DrawText("PLAYER WINS!", screenWidth / 2 - 90, screenHeight / 2, 30, GREEN);
            } else {
                DrawText("AI WINS!", screenWidth / 2 - 70, screenHeight / 2, 30, RED);
            }
            DrawText("Press R to restart", screenWidth / 2 - 85, screenHeight / 2 + 50, 20, WHITE);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// gcc main.c -o app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11