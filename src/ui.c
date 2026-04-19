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
    int frameSize = tex.height;
    int frameCount = tex.width / frameSize;
    int frame = animFrame % frameCount;
    Rectangle src = {frame * frameSize, 0, frameSize, frameSize};
    Rectangle dst = {px, py, GRID_CELL_SIZE, GRID_CELL_SIZE};
    DrawTexturePro(tex, src, dst, (Vector2){0, 0}, 0.0f, (Color){255, 255, 255, alpha});
}

static void DrawHealthDots(Unit *u)
{
    int dots = GetDots(u->type);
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

static void DrawGameGrid(int x, int y, const char *label, int team)
{
    DrawText(label, x, y - 24, 20, LIGHTGRAY);

    for (int cx = 0; cx < GRID_SIZE_X; cx++)
    {
        for (int cy = 0; cy < GRID_SIZE_Y; cy++)
        {
            int px = x + cx * GRID_CELL_SIZE;
            int py = y + cy * GRID_CELL_SIZE;

            if (hoverTeam == team && cx == hoverCellX && cy == hoverCellY)
            {
                DrawRectangle(px, py, GRID_CELL_SIZE, GRID_CELL_SIZE, (Color){255, 255, 255, 40});
            }

            DrawRectangleLines(px, py, GRID_CELL_SIZE, GRID_CELL_SIZE, DARKGRAY);
        }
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

static void DrawUnitBtn(const char *label, UnitType type, int y)
{
    Color bg = (chosen == type) ? (Color){100, 100, 200, 255} : DARKGRAY;
    DrawRectangle(PANEL_X, y, PANEL_BTN_W, PANEL_BTN_H, bg);
    DrawText(label, PANEL_X + 6, y + 9, 14, WHITE);
}

static void DrawUnitPanel(void)
{
    DrawText("UNITS", PANEL_X, PANEL_Y - 26, 18, WHITE);

    int y = PANEL_Y;
    DrawUnitBtn("Sword [A]", SWORD, y);
    y += PANEL_BTN_H + PANEL_BTN_GAP;
    DrawUnitBtn("Archer [S]", ARCHER, y);
    y += PANEL_BTN_H + PANEL_BTN_GAP;
    DrawUnitBtn("Lancer [D]", LANCER, y);
    y += PANEL_BTN_H + PANEL_BTN_GAP;
    DrawUnitBtn("Pawn [F]", PAWN, y);
    y += PANEL_BTN_H + PANEL_BTN_GAP;

    DrawText(TextFormat("Units: %d", unitCount), PANEL_X, y + 6, 14, WHITE);
}

void DrawUI(void)
{
    InitGridPositions();

    if (!state)
    {
        DrawGameGrid(enemyGridX, enemyGridY, "ENEMY", 1);
        DrawGameGrid(playerGridX, playerGridY, "PLAYER", 0);
        DrawUnitPanel();
    }

    DrawUnits();
}
