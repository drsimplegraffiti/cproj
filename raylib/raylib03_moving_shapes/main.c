#include "raylib.h"

// ============================================================
// What to understand
// ============================================================
// Moving shapes means using variables for position instead of hardcoded
// numbers. Every frame we change those variables (add velocity), then draw
// the shape at the new position. If a shape hits a window edge, we reverse
// its velocity so it bounces.
//
// Example of what happens over time (60 frames per second):
//   frame 1: circleX = 400  -> draw at 400
//   frame 2: circleX = 403  -> draw at 403
//   frame 3: circleX = 406  -> draw at 406
//
// Key concepts:
//   - Variables for x, y (position) and dx, dy (velocity/speed)
//   - Update position each frame: x += dx, y += dy
//   - Bounce: when x < 0 or x > windowWidth, flip dx to -dx
//   - Everything inside BeginDrawing()/EndDrawing() is redrawn every frame,
//     so moving shapes look smooth
//
// The pattern for every animated program:
//   1. UPDATE: change the variables (x += dx)
//   2. CHECK:  fix problems like hitting a wall (if ... dx = -dx)
//   3. DRAW:   draw using the current variables

int main(void) {

    // ===== SETUP (runs once) =====

    // "const" means these never change while the program runs.
    // screenWidth / screenHeight are constants so we can reuse them for
    // the bounce checks.
    const int screenWidth = 800;
    const int screenHeight = 500;

    InitWindow(screenWidth, screenHeight, "Lesson 3 - Moving Shapes");
    SetTargetFPS(60); // locks the loop to 60 frames per second

    // dx and dy mean "change in x" and "change in y" per frame.
    // They are speed AND direction:
    //   positive dx = moving right,  negative dx = moving left
    //   positive dy = moving DOWN,   negative dy = moving UP

    // ---- Moving circle ----
    // x and y are the CENTER of the circle.
    float circleX = 400.0f; // current X position (starting point)
    float circleY = 250.0f; // current Y position (starting point)
    float circleDX = 3.0f;  // horizontal speed in pixels per frame (delta X)
    float circleDY = 2.0f;  // vertical speed in pixels per frame (delta Y)
    float circleRadius = 40.0f;

    // ---- Moving rectangle ----
    // x and y are the TOP-LEFT corner of the rectangle.
    float rectX = 50.0f;
    float rectY = 50.0f;
    float rectDX = 4.0f; // moves 4 pixels right every frame
    float rectDY = 0.0f; // 0 = only moves horizontally
    float rectWidth = 100.0f;
    float rectHeight = 60.0f;

    // Why float? Positions and speeds can be fractional (e.g., 3.5 pixels),
    // which makes movement smoother. Raylib's DrawCircle and DrawRectangle
    // want whole-number (int) positions, so we cast with (int) when drawing.
    // Example: (int)403.5f gives 403.

    // ===== GAME LOOP (runs 60 times per second) =====
    while (!WindowShouldClose()) {

        // ---------- STEP 1: UPDATE ----------
        // Every frame, add velocity to position.
        // "x += dx" is a shortcut for "x = x + dx".
        //   - circleX += circleDX -> circle moves 3 pixels right each frame
        //   - circleY += circleDY -> circle moves 2 pixels down each frame
        //   - rectX   += rectDX   -> rectangle moves 4 pixels right each frame
        circleX += circleDX;
        circleY += circleDY;
        rectX += rectDX;
        rectY += rectDY;

        // ---------- STEP 2: BOUNCE ----------
        // If we only updated positions, shapes would fly off-screen and
        // disappear. So we check the edges. When a shape goes past one:
        //   (a) put it back inside the window
        //   (b) flip its speed (3 becomes -3) so it goes the other way
        //
        // Why "push back inside"? Without it, the shape can sit a few pixels
        // past the wall, the check triggers again next frame, and it flips
        // back and forth and gets stuck.

        // --- Circle, left / right ---
        // circleX is the center, so the left edge is (circleX - radius)
        // and the right edge is (circleX + radius).
        if (circleX - circleRadius < 0) {
            circleX = circleRadius; // push back inside (touching the wall)
            circleDX = -circleDX;   // was moving left, now moves right
        } else if (circleX + circleRadius > screenWidth) {
            circleX = screenWidth - circleRadius;
            circleDX = -circleDX; // was moving right, now moves left
        }

        // --- Circle, top / bottom (same idea, using Y) ---
        if (circleY - circleRadius < 0) {
            circleY = circleRadius;
            circleDY = -circleDY; // now moves down
        } else if (circleY + circleRadius > screenHeight) {
            circleY = screenHeight - circleRadius;
            circleDY = -circleDY; // now moves up
        }

        // --- Rectangle, left / right ---
        // rectX is the LEFT side, so the right side is (rectX + rectWidth).
        if (rectX < 0) {
            rectX = 0;
            rectDX = -rectDX;
        } else if (rectX + rectWidth > screenWidth) {
            rectX = screenWidth - rectWidth;
            rectDX = -rectDX;
        }

        // --- Rectangle, top / bottom ---
        // rectDY is 0, so this never triggers right now. It is here so the
        // rectangle bounces correctly if you give it a vertical speed.
        if (rectY < 0) {
            rectY = 0;
            rectDY = -rectDY;
        } else if (rectY + rectHeight > screenHeight) {
            rectY = screenHeight - rectHeight;
            rectDY = -rectDY;
        }

        // ---------- STEP 3: DRAW ----------
        // Positions are updated, now draw everything.
        BeginDrawing();
        ClearBackground(RAYWHITE); // erase the previous frame

        DrawText("Moving Shapes - Lesson 3", 10, 10, 20, DARKGRAY);

        // DrawCircle takes int x, int y but a FLOAT radius, so no cast is
        // needed for circleRadius.
        DrawCircle((int)circleX, (int)circleY, circleRadius, RED);
        DrawRectangle((int)rectX, (int)rectY, (int)rectWidth, (int)rectHeight,
                      BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// Compile (Linux):
// gcc main.c -o app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
// gcc main.c -o app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

//
//  ASCII Visual (one frame)
// (0,0)                                                (800,0)
// +------------------------------------------------------------------+
// | Moving Shapes - Lesson 3                                         |
// |                                                                  |
// |                                                                  |
// |        +----------------+                                        |
// |        |   BLUE RECT    |  rectX=50, rectY=50, moving right      |
// |        +----------------+                                        |
// |                                                                  |
// |             ( RED CIRCLE )                                       |
// |             circleX=400, circleY=250, bouncing around            |
// |                                                                  |
// |                                                                  |
// +------------------------------------------------------------------+
// (0,500)                                                (800,500)
