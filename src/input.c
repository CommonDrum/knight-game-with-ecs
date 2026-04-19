#include <raylib.h>
#include "game.h"
#include "input.h"

void Input(void)
{
    // Map screen mouse to virtual base resolution
    Vector2 raw = GetMousePosition();
    Vector2 mouse = {
        (raw.x - mouseOffsetX) / mouseScale,
        (raw.y - mouseOffsetY) / mouseScale
    };

    // Keyboard shortcuts
    if (IsKeyPressed(KEY_A))
        chosen = SWORD;
    if (IsKeyPressed(KEY_S))
        chosen = ARCHER;
    if (IsKeyPressed(KEY_SPACE))
        state = !state;

    // Placement phase only
    if (state) return;

    // Hover tracking on player grid
    hoverCellX = -1;
    hoverCellY = -1;
    int mx = (int)mouse.x - playerGridX;
    int my = (int)mouse.y - playerGridY;
    if (mx >= 0 && my >= 0)
    {
        int cx = mx / GRID_CELL_SIZE;
        int cy = my / GRID_CELL_SIZE;
        if (cx < GRID_SIZE_X && cy < GRID_SIZE_Y)
        {
            hoverCellX = cx;
            hoverCellY = cy;
        }
    }

    // Left-click: place unit or click buttons
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        // Check unit panel buttons
        if (mouse.x >= PANEL_X && mouse.x <= PANEL_X + PANEL_BTN_W)
        {
            if (mouse.y >= PANEL_Y && mouse.y <= PANEL_Y + PANEL_BTN_H)
                chosen = SWORD;
            int archerY = PANEL_Y + PANEL_BTN_H + PANEL_BTN_GAP;
            if (mouse.y >= archerY && mouse.y <= archerY + PANEL_BTN_H)
                chosen = ARCHER;
        }

        // Place on grid
        if (hoverCellX >= 0 && hoverCellY >= 0
            && placementGrid[hoverCellX][hoverCellY] == NONE
            && unitCount < MAX_UNITS)
        {
            placementGrid[hoverCellX][hoverCellY] = chosen;

            Unit *u = &units[unitCount++];
            u->type = chosen;
            u->hp = GetMaxHp(chosen);
            u->team = 0;
            u->pos.x = playerGridX + hoverCellX * GRID_CELL_SIZE;
            u->pos.y = playerGridY + hoverCellY * GRID_CELL_SIZE;
        }
    }

    // Right-click: remove unit
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
    {
        if (hoverCellX >= 0 && hoverCellY >= 0
            && placementGrid[hoverCellX][hoverCellY] != NONE)
        {
            // Find and remove the unit at this cell
            float cellX = playerGridX + hoverCellX * GRID_CELL_SIZE;
            float cellY = playerGridY + hoverCellY * GRID_CELL_SIZE;

            for (int i = 0; i < unitCount; i++)
            {
                if ((int)units[i].pos.x == (int)cellX && (int)units[i].pos.y == (int)cellY)
                {
                    units[i] = units[unitCount - 1];
                    unitCount--;
                    break;
                }
            }

            placementGrid[hoverCellX][hoverCellY] = NONE;
        }
    }
}
