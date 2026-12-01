#include "raylib.h"
#include <math.h>    // for sinf()

// What to understand
//
// Textures are images loaded into GPU memory for fast drawing:
//   - GenImageColor(width, height, color)   -> create a solid-color image in RAM
//   - LoadTextureFromImage(image)           -> upload image to GPU as a texture
//   - UnloadImage(image)                    -> free the RAM image after upload
//   - UnloadTexture(texture)                -> free the GPU texture when done
//   - DrawTexture(texture, x, y, tint)      -> draw texture at position
//   - DrawTextureEx(texture, pos, rotation, scale, tint) -> draw with rotation/scale
//   - DrawTexturePro(texture, source, dest, origin, rotation, tint) -> advanced
//
// Key concepts:
//   - Always UnloadImage() after LoadTextureFromImage() (RAM image no longer needed)
//   - Always UnloadTexture() before CloseWindow() to free GPU memory
//   - Textures are identified by their id (an integer handle)
//   - You can tint textures with Color (e.g., WHITE = no tint, RED = red overlay)

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 500;

    InitWindow(screenWidth, screenHeight, "Lesson 7 - Images & Textures");
    SetTargetFPS(60);

    // --- Create a simple texture programmatically (no external file needed) ---
    Image spriteImage = GenImageColor(64, 64, GOLD);  // 64x64 gold square in RAM
    Texture2D sprite = LoadTextureFromImage(spriteImage); // upload to GPU
    UnloadImage(spriteImage);                          // free RAM, keep GPU texture

    // A second texture: a blue gradient-like square
    Image playerImage = GenImageColor(48, 48, BLUE);
    Texture2D playerTex = LoadTextureFromImage(playerImage);
    UnloadImage(playerImage);

    // Texture positions and state
    float spriteX = 100.0f;
    float spriteY = 200.0f;
    float spriteRotation = 0.0f;
    float spriteScale = 1.0f;

    float playerX = 600.0f;
    float playerY = 250.0f;

    while (!WindowShouldClose()) {
        // --- UPDATE ---
        // Rotate and pulse the gold sprite
        spriteRotation += 2.0f;
        spriteScale = 1.0f + 0.2f * sinf(GetTime() * 3.0f);

        // Move player texture with arrow keys
        if (IsKeyDown(KEY_LEFT)) playerX -= 4.0f;
        if (IsKeyDown(KEY_RIGHT)) playerX += 4.0f;
        if (IsKeyDown(KEY_UP)) playerY -= 4.0f;
        if (IsKeyDown(KEY_DOWN)) playerY += 4.0f;

        // Keep player in bounds
        if (playerX < 0) playerX = 0;
        if (playerX + playerTex.width > screenWidth) playerX = screenWidth - playerTex.width;
        if (playerY < 0) playerY = 0;
        if (playerY + playerTex.height > screenHeight) playerY = screenHeight - playerTex.height;

        // --- DRAW ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Lesson 7 - Images & Textures", 10, 10, 20, DARKGRAY);
        DrawText("Arrow keys -> Move blue texture", 10, 40, 20, DARKGRAY);
        DrawText("Gold sprite rotates and pulses automatically", 10, 65, 20, DARKGRAY);

        // Draw gold sprite with rotation and scaling (centered on its position)
        DrawTextureEx(
            sprite,
            (Vector2){spriteX, spriteY},
            spriteRotation,
            spriteScale,
            WHITE
        );

        // Draw player blue texture (tinted white = original color)
        DrawTexture(playerTex, (int)playerX, (int)playerY, WHITE);

        // Draw some textured rectangles with different tints
        DrawTextureEx(sprite, (Vector2){400, 100}, 0, 0.5f, RED);
        DrawTextureEx(sprite, (Vector2){500, 100}, 0, 0.5f, GREEN);
        DrawTextureEx(sprite, (Vector2){600, 100}, 0, 0.5f, BLUE);

        EndDrawing();
    }

    // --- CLEANUP: free GPU textures ---
    UnloadTexture(sprite);
    UnloadTexture(playerTex);

    CloseWindow();
    return 0;
}

// gcc main.c -o app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11