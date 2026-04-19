#include <raylib.h>
#include "game.h"
#include "input.h"

static bool HitTestGrid(Vector2 mouse, int gx, int gy, int *cx, int *cy)
{
    int mx = (int)mouse.x - gx;
    int my = (int)mouse.y - gy;
    if (mx < 0 || my < 0) return false;
    *cx = mx / GRID_CELL_SIZE;
    *cy = my / GRID_CELL_SIZE;
    return (*cx < GRID_SIZE_X && *cy < GRID_SIZE_Y);
}

void Input(void)
{
    Vector2 raw = GetMousePosition();
    Vector2 mouse = {
        (raw.x - mouseOffsetX) / mouseScale,
        (raw.y - mouseOffsetY) / mouseScale
    };

    if (IsKeyPressed(KEY_A)) chosen = SWORD;
    if (IsKeyPressed(KEY_S)) chosen = ARCHER;
    if (IsKeyPressed(KEY_D)) chosen = LANCER;
    if (IsKeyPressed(KEY_F)) chosen = PAWN;
    if (IsKeyPressed(KEY_SPACE)) state = !state;

    if (state) return;

    // Hover tracking on both grids
    hoverCellX = -1;
    hoverCellY = -1;
    hoverTeam = -1;
    int cx, cy;
    if (HitTestGrid(mouse, playerGridX, playerGridY, &cx, &cy))
    {
        hoverCellX = cx; hoverCellY = cy; hoverTeam = 0;
    }
    else if (HitTestGrid(mouse, enemyGridX, enemyGridY, &cx, &cy))
    {
        hoverCellX = cx; hoverCellY = cy; hoverTeam = 1;
    }

    // Left-click: place unit or click buttons
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        // Check unit panel buttons
        if (mouse.x >= PANEL_X && mouse.x <= PANEL_X + PANEL_BTN_W)
        {
            int by = PANEL_Y;
            if (mouse.y >= by && mouse.y <= by + PANEL_BTN_H) chosen = SWORD;
            by += PANEL_BTN_H + PANEL_BTN_GAP;
            if (mouse.y >= by && mouse.y <= by + PANEL_BTN_H) chosen = ARCHER;
            by += PANEL_BTN_H + PANEL_BTN_GAP;
            if (mouse.y >= by && mouse.y <= by + PANEL_BTN_H) chosen = LANCER;
            by += PANEL_BTN_H + PANEL_BTN_GAP;
            if (mouse.y >= by && mouse.y <= by + PANEL_BTN_H) chosen = PAWN;
        }

        // Place on grid
        if (hoverCellX >= 0 && hoverTeam >= 0 && unitCount < MAX_UNITS)
        {
            UnitType (*grid)[GRID_SIZE_Y] = (hoverTeam == 0) ? playerPlacement : enemyPlacement;
            int gx = (hoverTeam == 0) ? playerGridX : enemyGridX;
            int gy = (hoverTeam == 0) ? playerGridY : enemyGridY;

            if (grid[hoverCellX][hoverCellY] == NONE)
            {
                grid[hoverCellX][hoverCellY] = chosen;

                Unit *u = &units[unitCount++];
                u->type = chosen;
                u->hp = GetMaxHp(chosen);
                u->team = hoverTeam;
                u->attackTimer = 0;
                u->deathTimer = 0;
                u->anim = ANIM_IDLE;
                u->pos.x = gx + hoverCellX * GRID_CELL_SIZE;
                u->pos.y = gy + hoverCellY * GRID_CELL_SIZE;
            }
        }
    }

    // Right-click: remove unit
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
    {
        if (hoverCellX >= 0 && hoverTeam >= 0)
        {
            UnitType (*grid)[GRID_SIZE_Y] = (hoverTeam == 0) ? playerPlacement : enemyPlacement;
            int gx = (hoverTeam == 0) ? playerGridX : enemyGridX;
            int gy = (hoverTeam == 0) ? playerGridY : enemyGridY;

            if (grid[hoverCellX][hoverCellY] != NONE)
            {
                float cellX = gx + hoverCellX * GRID_CELL_SIZE;
                float cellY = gy + hoverCellY * GRID_CELL_SIZE;

                for (int i = 0; i < unitCount; i++)
                {
                    if ((int)units[i].pos.x == (int)cellX && (int)units[i].pos.y == (int)cellY)
                    {
                        units[i] = units[unitCount - 1];
                        unitCount--;
                        break;
                    }
                }
                grid[hoverCellX][hoverCellY] = NONE;
            }
        }
    }
}
