#include <raylib.h>
#include "game.h"
#include "ui.h"

void InitGridPositions(void)
{
    int gridW = GRID_SIZE_X * GRID_CELL_SIZE;
    int gridH = GRID_SIZE_Y * GRID_CELL_SIZE;
    int totalH = gridH * 2 + GRID_GAP;

    int centerX = BASE_W / 2 - gridW / 2;
    int startY = BASE_H / 2 - totalH / 2;

    enemyGridX = centerX;
    enemyGridY = startY;
    playerGridX = centerX;
    playerGridY = startY + gridH + GRID_GAP;
}

static void DrawUnitSprite(Texture2D tex, int px, int py, unsigned char alpha)
{
    int frameCount = tex.width / SPRITE_FRAME_SIZE;
    int frame = animFrame % frameCount;
    Rectangle src = {frame * SPRITE_FRAME_SIZE, 0, SPRITE_FRAME_SIZE, SPRITE_FRAME_SIZE};
    Rectangle dst = {px, py, GRID_CELL_SIZE, GRID_CELL_SIZE};
    DrawTexturePro(tex, src, dst, (Vector2){0, 0}, 0.0f, (Color){255, 255, 255, alpha});
}

static void DrawHealthDots(Unit *u)
{
    int dots = (u->type == SWORD) ? SWORD_DOTS : ARCHER_DOTS;
    int dotR = 2;
    int dotSpacing = dotR * 2 + 2;
    int totalW = dots * dotSpacing - 2;
    int startX = (int)u->pos.x + GRID_CELL_SIZE / 2 - totalW / 2;
    int dotY = (int)u->pos.y + GRID_CELL_SIZE - dotR - 1;

    for (int i = 0; i < dots; i++)
    {
        int dotIndex = dots - 1 - i;
        int hpForDot = u->hp - dotIndex * HP_PER_DOT;

        Color c;
        if (hpForDot >= HP_PER_DOT)
            c = (Color){0, 200, 0, 150};
        else if (hpForDot == 2)
            c = (Color){255, 165, 0, 150};
        else if (hpForDot == 1)
            c = (Color){200, 0, 0, 150};
        else
            c = (Color){0, 0, 0, 100};

        DrawCircle(startX + i * dotSpacing + dotR, dotY, dotR, c);
    }
}

static void DrawGameGrid(int x, int y, const char *label)
{
    DrawText(label, x, y - 24, 20, LIGHTGRAY);

    for (int cx = 0; cx < GRID_SIZE_X; cx++)
    {
        for (int cy = 0; cy < GRID_SIZE_Y; cy++)
        {
            int px = x + cx * GRID_CELL_SIZE;
            int py = y + cy * GRID_CELL_SIZE;
            DrawRectangleLines(px, py, GRID_CELL_SIZE, GRID_CELL_SIZE, DARKGRAY);
        }
    }
}

static void DrawPlayerGridWithHover(void)
{
    DrawGameGrid(playerGridX, playerGridY, "PLAYER");

    if (hoverCellX >= 0 && hoverCellY >= 0)
    {
        int px = playerGridX + hoverCellX * GRID_CELL_SIZE;
        int py = playerGridY + hoverCellY * GRID_CELL_SIZE;
        DrawRectangle(px, py, GRID_CELL_SIZE, GRID_CELL_SIZE, (Color){255, 255, 255, 40});
    }
}

static void DrawUnits(void)
{
    for (int i = 0; i < unitCount; i++)
    {
        Unit *u = &units[i];
        unsigned char alpha = (u->hp <= 0) ? 100 : 255;
        Texture2D tex = GetUnitTexture(u->type, u->anim, u->team);
        DrawUnitSprite(tex, (int)u->pos.x, (int)u->pos.y, alpha);

        if (u->hp > 0)
            DrawHealthDots(u);
    }
}

static void DrawUnitPanel(void)
{
    DrawText("UNITS", PANEL_X, PANEL_Y - 30, 20, WHITE);

    Color swordBg = (chosen == SWORD) ? RED : DARKGRAY;
    DrawRectangle(PANEL_X, PANEL_Y, PANEL_BTN_W, PANEL_BTN_H, swordBg);
    DrawText("Sword [A]", PANEL_X + 8, PANEL_Y + 12, 16, WHITE);

    int archerY = PANEL_Y + PANEL_BTN_H + PANEL_BTN_GAP;
    Color archerBg = (chosen == ARCHER) ? GREEN : DARKGRAY;
    DrawRectangle(PANEL_X, archerY, PANEL_BTN_W, PANEL_BTN_H, archerBg);
    DrawText("Archer [S]", PANEL_X + 4, archerY + 12, 16, WHITE);

    DrawText(TextFormat("Placed: %d", unitCount), PANEL_X, archerY + PANEL_BTN_H + 20, 16, WHITE);
}

void DrawUI(void)
{
    InitGridPositions();

    if (!state)
    {
        DrawGameGrid(enemyGridX, enemyGridY, "ENEMY");
        DrawPlayerGridWithHover();
        DrawUnitPanel();
    }

    DrawUnits();
}
