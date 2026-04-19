#include <math.h>
#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "../lib/raygui.h"
#include "game.h"
#include "input.h"
#include "ai.h"
#include "ui.h"

static Texture2D LoadPixelTexture(const char *path)
{
    Texture2D tex = LoadTexture(path);
    SetTextureFilter(tex, TEXTURE_FILTER_POINT);
    return tex;
}

int main(void)
{
    InitWindow(1200, 800, "Mech Blade");
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetTargetFPS(60);

    RenderTexture2D target = LoadRenderTexture(BASE_W, BASE_H);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

    // Load all sprite sheets
    texSwordIdle[0]   = LoadPixelTexture("assets/Units/Blue Units/Warrior/Warrior_Idle.png");
    texSwordIdle[1]   = LoadPixelTexture("assets/Units/Red Units/Warrior/Warrior_Idle.png");
    texSwordRun[0]    = LoadPixelTexture("assets/Units/Blue Units/Warrior/Warrior_Run.png");
    texSwordRun[1]    = LoadPixelTexture("assets/Units/Red Units/Warrior/Warrior_Run.png");
    texSwordAttack[0] = LoadPixelTexture("assets/Units/Blue Units/Warrior/Warrior_Attack1.png");
    texSwordAttack[1] = LoadPixelTexture("assets/Units/Red Units/Warrior/Warrior_Attack1.png");

    texArcherIdle[0]   = LoadPixelTexture("assets/Units/Blue Units/Archer/Archer_Idle.png");
    texArcherIdle[1]   = LoadPixelTexture("assets/Units/Red Units/Archer/Archer_Idle.png");
    texArcherRun[0]    = LoadPixelTexture("assets/Units/Blue Units/Archer/Archer_Run.png");
    texArcherRun[1]    = LoadPixelTexture("assets/Units/Red Units/Archer/Archer_Run.png");
    texArcherAttack[0] = LoadPixelTexture("assets/Units/Blue Units/Archer/Archer_Shoot.png");
    texArcherAttack[1] = LoadPixelTexture("assets/Units/Red Units/Archer/Archer_Shoot.png");

    InitGridPositions();
    SpawnEnemies();

    while (!WindowShouldClose())
    {
        float scale = fminf((float)GetScreenWidth() / BASE_W, (float)GetScreenHeight() / BASE_H);
        mouseOffsetX = (GetScreenWidth() - BASE_W * scale) * 0.5f;
        mouseOffsetY = (GetScreenHeight() - BASE_H * scale) * 0.5f;
        mouseScale = scale;

        animTimer += GetFrameTime();
        if (animTimer >= 1.0f / ANIM_FPS)
        {
            animTimer -= 1.0f / ANIM_FPS;
            animFrame++;
        }

        Input();
        if (state)
        {
            ai();
        }

        BeginTextureMode(target);
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        DrawUI();
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        Rectangle src = {0, 0, BASE_W, -BASE_H};
        Rectangle dst = {mouseOffsetX, mouseOffsetY, BASE_W * scale, BASE_H * scale};
        DrawTexturePro(target.texture, src, dst, (Vector2){0, 0}, 0.0f, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(target);
    UnloadTexture(texSwordIdle[0]);
    UnloadTexture(texSwordIdle[1]);
    UnloadTexture(texSwordRun[0]);
    UnloadTexture(texSwordRun[1]);
    UnloadTexture(texSwordAttack[0]);
    UnloadTexture(texSwordAttack[1]);
    UnloadTexture(texArcherIdle[0]);
    UnloadTexture(texArcherIdle[1]);
    UnloadTexture(texArcherRun[0]);
    UnloadTexture(texArcherRun[1]);
    UnloadTexture(texArcherAttack[0]);
    UnloadTexture(texArcherAttack[1]);
    CloseWindow();
    return 0;
}
