#include <raylib.h>
#include "core/game.h"
#include "ui/grid.h"

UnitType basic_setup[GRID_SIZE_Y][GRID_SIZE_X] = {
    {NONE, NONE, NONE, NONE, NONE,   NONE,  NONE, NONE, NONE, NONE},
    {NONE, NONE, NONE, NONE, NONE,   NONE,  NONE, NONE, NONE, NONE},
    {NONE, NONE, NONE, NONE, NONE,   NONE,  NONE, NONE, NONE, NONE},
    {NONE, NONE, NONE, NONE, ARCHER, SWORD, NONE, NONE, NONE, NONE},
    {NONE, NONE, NONE, NONE, NONE,   NONE,  NONE, NONE, NONE, NONE},
    {NONE, NONE, NONE, NONE, NONE,   NONE,  NONE, NONE, NONE, NONE},
};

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
    Vector2 mouse = GetScreenToWorld2D(GetMousePosition(), camera);

    for (int r = 0; r <= GRID_SIZE_Y; r++)
    {
        for (int c = 0; c <= GRID_SIZE_X; c++)
        {
            Vector2 field = {0, 0};
            Vector2 pos = {x + (GRID_CELL_SIZE * c), y + (GRID_CELL_SIZE * r)};

            if (check_overlap(mouse, pos))
            {
                field = (Vector2){pos.x + GRID_CELL_SIZE / 2, pos.y + GRID_CELL_SIZE / 2};
                DrawCircle(field.x, field.y, 10, BLACK);
                highlightedField = field;
            }
            DrawLine(x + (GRID_CELL_SIZE * c), y, x + (GRID_CELL_SIZE * c), y + (GRID_CELL_SIZE * GRID_SIZE_Y), BLACK);
        }

        DrawLine(x, y + (GRID_CELL_SIZE * r), x + (GRID_CELL_SIZE * GRID_SIZE_X), y + (GRID_CELL_SIZE * r), BLACK);
    }
}
