#include "vendor/raylib/raylib.h"
#include <cmath>

int main()
{
    InitWindow(960, 600, "MyGame");
    SetTargetFPS(60);

    Vector2 player{464.0f, 284.0f};
    const float speed = 240.0f; // Pixels per second.
    const float size = 32.0f;

    while (!WindowShouldClose())
    {
        Vector2 direction{0.0f, 0.0f};
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) direction.x += 1.0f;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  direction.x -= 1.0f;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  direction.y += 1.0f;
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    direction.y -= 1.0f;

        const float deltaTime = GetFrameTime();
        player.x += direction.x * speed * deltaTime;
        player.y += direction.y * speed * deltaTime;

        BeginDrawing();
        ClearBackground(Color{24, 28, 38, 255});
        DrawRectangleV(player, Vector2{size, size}, SKYBLUE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
