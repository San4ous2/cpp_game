#include "Enemy.hpp"
#include <cmath>


Enemy::Enemy(float x,float y) : position{x,y}
{
}
void Enemy::Update(float deltaTime)
{
    Vector2 direction{1.0f, 0.0f};
   
    prevposition = position;
    position.x += direction.x * speed  * deltaTime;
    position.y += direction.y * speed  * deltaTime;
    CheckScreenEdges();
}
void Enemy::SetSpeed(float newSpeed)
{
    speed = newSpeed;
}
void Enemy::Draw() const
{
    Rectangle source{0.0f,0.0f,texture.width,texture.height};
    Rectangle dest{position.x,position.y,size,size};
    DrawTexturePro(texture, source, dest, {0.0f, 0.0f}, 0.0f, WHITE);
}
void Enemy::loadSprite(const char* path)
{
    texture = LoadTexture(path);
}
void Enemy::unloadSprite()
{
    UnloadTexture(texture);
}

void Enemy::CheckScreenEdges()
{
    if (position.x < 0) position.x = 0;
    if (position.y < 0) position.y = 0;
    if (position.x + size > GetScreenWidth()) position.x = GetScreenWidth() - size;
    if (position.y + size > GetScreenHeight()) position.y = GetScreenHeight() - size;
}

Rectangle Enemy::GetBounds() const
{
    return Rectangle{position.x, position.y, size, size};
}
void Enemy::CheckCollision(Rectangle other)
{
    if (CheckCollisionRecs(GetBounds(), other))
    {
        position = prevposition;
    }
}