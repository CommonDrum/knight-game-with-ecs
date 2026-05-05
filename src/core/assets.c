#include "assets.h"

Texture2D archerSprite;
Texture2D knightSprite;
Texture2D mainMenuBg;
Texture2D battlefieldBg;

void load_assets()
{
    Image image = LoadImage("assets/archer.png");
    archerSprite = LoadTextureFromImage(image);
    SetTextureFilter(archerSprite, TEXTURE_FILTER_POINT);
    UnloadImage(image);

    image = LoadImage("assets/knight_1.png");
    knightSprite = LoadTextureFromImage(image);
    SetTextureFilter(knightSprite, TEXTURE_FILTER_POINT);
    UnloadImage(image);

    image = LoadImage("assets/main_menu.png");
    mainMenuBg = LoadTextureFromImage(image);
    SetTextureFilter(mainMenuBg, TEXTURE_FILTER_POINT);
    UnloadImage(image);

    image = LoadImage("assets/battlefield.png");
    battlefieldBg = LoadTextureFromImage(image);
    SetTextureFilter(battlefieldBg, TEXTURE_FILTER_POINT);
    UnloadImage(image);
}
