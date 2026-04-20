#include <raylib.h>
#include "settings.h"
#define UNIT_SIZE  16

void DrawChosen()
{
    if (chosen == SWORD)
    {
        DrawRectangle(ICON_SIZE, ICON_SIZE, ICON_SIZE / 2, ICON_SIZE / 2, RED);
    }
    if (chosen == ARCHER)
    {
        DrawCircle(ICON_SIZE, ICON_SIZE, ICON_SIZE / 4, GREEN);
    }

    for (int i = 0; i < 10; i++)
    {
        switch (units[i].type)
        {
        case ARCHER:
            DrawCircle(units[i].pos.x, units[i].pos.y, ICON_SIZE / 4, GREEN);
            break;
        case SWORD:
            DrawRectangle(units[i].pos.x, units[i].pos.y, units[i].pos.x + UNIT_SIZE, units[i].pos.y - UNIT_SIZE, RED);
            break;
        default:
            break;
        }
    }
}

bool check_overlap(Vector2 mouse, Vector2 cell)
{
    return (
        mouse.x >= cell.x &&
        mouse.x <  cell.x + GRID_CELL_SIZE &&
        mouse.y >= cell.y &&
        mouse.y <  cell.y + GRID_CELL_SIZE);
}

void DrawGameGrid(int x, int y)
{
    Vector2 mouse = GetScreenToWorld2D(GetMousePosition(),camera);

    for (int r = 0; r <= GRID_SIZE_Y; r++)
    {
        for (int c = 0; c <= GRID_SIZE_X; c++)
        {
            Vector2 field = {0,0};
            Vector2 pos = {x + (GRID_CELL_SIZE*c), y + (GRID_CELL_SIZE*r)};
            
            if (check_overlap(mouse,pos))
            {
                field = (Vector2){pos.x + GRID_CELL_SIZE/2 ,pos.y +GRID_CELL_SIZE/2};
                DrawCircle(field.x, field.y,10,BLACK);
                highlightedField = field;
            }
            DrawLine(x + (GRID_CELL_SIZE*c),y,x + (GRID_CELL_SIZE*c),y + (GRID_CELL_SIZE * GRID_SIZE_Y),BLACK); //Vertical

        }

        DrawLine(x, y + (GRID_CELL_SIZE * r), x + (GRID_CELL_SIZE * GRID_SIZE_X), y + (GRID_CELL_SIZE * r), BLACK); // Horizontal
    }
}