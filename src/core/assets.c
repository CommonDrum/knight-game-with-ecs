#include "assets.h"

Texture2D archerSprite;
Texture2D knightSprite;

void load_assets()
{
    Image image = LoadImage("assets/archer.png");
    archerSprite = LoadTextureFromImage(image);
    UnloadImage(image);

    image = LoadImage("assets/knight_1.png");
    knightSprite = LoadTextureFromImage(image);
    UnloadImage(image);
}
