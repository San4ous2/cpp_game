#include "Player.hpp"
#include <cmath>


Player::Player(float x,float y) : position{x,y}
{
}
void Player::Update(float deltaTime)
{
    Vector2 direction{0.0f, 0.0f};
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) direction.x += 1.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  direction.x -= 1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  direction.y += 1.0f;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    direction.y -= 1.0f;
    
    position.x += direction.x * speed * deltaTime;
    position.y += direction.y * speed * deltaTime;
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