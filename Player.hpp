#include "vendor/raylib/raylib.h"
class Player
{
    private:
        Vector2 position;
        float size = 100.0f;
        float speed = 0.0f;
        Texture2D texture;
    public:
        Player(float x,float y);
        void Update(float deltaTime);
        void Draw() const;
        void SetSpeed(float newSpeed);
        void loadSprite(const char* path);
        void unloadSprite();
};