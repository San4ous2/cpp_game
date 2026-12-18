#include "vendor/raylib/raylib.h"
#include <cmath>
#include "Player.hpp"
#include "Enemy.hpp"

int main()
{   
    InitWindow(960, 600, "MyGame");
    SetTargetFPS(60);

    Player player(480.0f, 300.0f);
    player.SetSpeed(240.0f);
    player.loadSprite("assets/broky.png");

    Enemy enemy(200.0f, 300.0f);
    enemy.SetSpeed(20.0f);
    enemy.loadSprite("assets/enemy.png");

    while (!WindowShouldClose())
    {
        player.Update(GetFrameTime(),1);
        enemy.Update(GetFrameTime());
        BeginDrawing();
        ClearBackground(Color{24, 28, 38, 255});
        player.Draw();
        enemy.Draw();
        player.CheckCollision(enemy.GetBounds());
        enemy.CheckCollision(player.GetBounds());

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
