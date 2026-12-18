#include "vendor/raylib/raylib.h"
class Player
{
    private:
        Vector2 position;
        Vector2 prevposition;
        float size = 100.0f;
        float speed = 0.0f;
        Texture2D texture;
        void CheckScreenEdges();
        
    public:
        Player(float x,float y);
        void Update(float deltaTime,int playerct);
        void Draw() const;
        void SetSpeed(float newSpeed);
        void loadSprite(const char* path);
        void unloadSprite();
        Rectangle GetBounds() const;
        void CheckCollision(Rectangle other);
};