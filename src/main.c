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

#define LOAD_UNIT(var, color, folder, file) \
    var[0] = LoadPixelTexture("assets/Units/Blue Units/" folder "/" file); \
    var[1] = LoadPixelTexture("assets/Units/Red Units/" folder "/" file)

int main(void)
{
    InitWindow(1200, 800, "Mech Blade");
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetTargetFPS(60);

    RenderTexture2D target = LoadRenderTexture(BASE_W, BASE_H);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

    LOAD_UNIT(texSwordIdle,   x, "Warrior", "Warrior_Idle.png");
    LOAD_UNIT(texSwordRun,    x, "Warrior", "Warrior_Run.png");
    LOAD_UNIT(texSwordAttack, x, "Warrior", "Warrior_Attack1.png");

    LOAD_UNIT(texArcherIdle,   x, "Archer", "Archer_Idle.png");
    LOAD_UNIT(texArcherRun,    x, "Archer", "Archer_Run.png");
    LOAD_UNIT(texArcherAttack, x, "Archer", "Archer_Shoot.png");

    LOAD_UNIT(texLancerIdle,   x, "Lancer", "Lancer_Idle.png");
    LOAD_UNIT(texLancerRun,    x, "Lancer", "Lancer_Run.png");
    LOAD_UNIT(texLancerAttack, x, "Lancer", "Lancer_Right_Attack.png");

    LOAD_UNIT(texPawnIdle,   x, "Pawn", "Pawn_Idle Knife.png");
    LOAD_UNIT(texPawnRun,    x, "Pawn", "Pawn_Run Knife.png");
    LOAD_UNIT(texPawnAttack, x, "Pawn", "Pawn_Interact Knife.png");

    InitGridPositions();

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
    CloseWindow();
    return 0;
}
