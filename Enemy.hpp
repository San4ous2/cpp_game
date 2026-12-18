#include "vendor/raylib/raylib.h"
class Enemy
{
    private:
        Vector2 prevposition;
        Vector2 position;
        float size = 100.0f;
        float speed = 0.0f;
        Texture2D texture;
        void CheckScreenEdges();
        
    public:
        Enemy(float x,float y);
        void Update(float deltaTime);
        void Draw() const;
        void SetSpeed(float newSpeed);
        void loadSprite(const char* path);
        void unloadSprite();
        Rectangle GetBounds() const;
        void CheckCollision(Rectangle other);
};