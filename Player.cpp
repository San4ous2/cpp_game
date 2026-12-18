#include "Player.hpp"
#include <cmath>


Player::Player(float x,float y) : position{x,y}
{
}
void Player::Update(float deltaTime,int playerct )
{
    Vector2 direction{0.0f, 0.0f};
    if( playerct == 1 )
    {
        if (IsKeyDown(KEY_D) )  direction.x += 1.0f;
        if (IsKeyDown(KEY_A) )  direction.x -= 1.0f;
        if (IsKeyDown(KEY_S) )  direction.y += 1.0f;
        if (IsKeyDown(KEY_W) )  direction.y -= 1.0f;
    }
    else if( playerct == 2 )
    {
        if (IsKeyDown(KEY_RIGHT) )  direction.x += 1.0f;
        if (IsKeyDown(KEY_LEFT) )  direction.x -= 1.0f;
        if (IsKeyDown(KEY_DOWN) )  direction.y += 1.0f;
        if (IsKeyDown(KEY_UP) )  direction.y -= 1.0f;
    }
    
    prevposition = position;
    position.x += direction.x * speed * deltaTime;
    position.y += direction.y * speed * deltaTime;
    CheckScreenEdges();
}
void Player::SetSpeed(float newSpeed)
{
    speed = newSpeed;
}
void Player::Draw() const
{
    Rectangle source{0.0f,0.0f,texture.width,texture.height};
    Rectangle dest{position.x,position.y,size,size};
    DrawTexturePro(texture, source, dest, {0.0f, 0.0f}, 0.0f, WHITE);
}
void Player::loadSprite(const char* path)
{
    texture = LoadTexture(path);
}
void Player::unloadSprite()
{
    UnloadTexture(texture);
}

void Player::CheckScreenEdges()
{
    if (position.x < 0) position.x = 0;
    if (position.y < 0) position.y = 0;
    if (position.x + size > GetScreenWidth()) position.x = GetScreenWidth() - size;
    if (position.y + size > GetScreenHeight()) position.y = GetScreenHeight() - size;
}

Rectangle Player::GetBounds() const
{
    return Rectangle{position.x, position.y, size, size};
}

void Player::CheckCollision(Rectangle other)
{
    if (CheckCollisionRecs(GetBounds(), other))
    {
        position = prevposition;
    }
}