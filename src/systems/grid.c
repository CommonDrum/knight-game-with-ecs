#include <raylib.h>
#include "core/game.h"

bool check_overlap(Vector2 mouse, Vector2 cell)
{
    return (
        mouse.x >= cell.x &&
        mouse.x <  cell.x + GRID_CELL_SIZE &&
        mouse.y >= cell.y &&
        mouse.y <  cell.y + GRID_CELL_SIZE);
}

void draw_grid_system(int e)
{
    MASK_CHECK(e, MASK_GRID | MASK_POSITION);
    Vector2 main_pos = position_c[e];
    Vector2 mouse = GetScreenToWorld2D(GetMousePosition(), camera);

    highlightedField = (Vector2){0, 0};

    for (int r = 0; r <= GRID_SIZE_Y; r++)
    {
        for (int c = 0; c <= GRID_SIZE_X; c++)
        {
            Vector2 field = {0, 0};
            Vector2 pos = {main_pos.x + (GRID_CELL_SIZE * c), main_pos.y + (GRID_CELL_SIZE * r)};

            if (check_overlap(mouse, pos))
            {
                field = (Vector2){pos.x + GRID_CELL_SIZE / 2, pos.y + GRID_CELL_SIZE / 2};
                DrawCircle(field.x, field.y, 10, BLACK);
                highlightedField = field;
            }
            DrawLine(main_pos.x + (GRID_CELL_SIZE * c), main_pos.y, main_pos.x + (GRID_CELL_SIZE * c), main_pos.y + (GRID_CELL_SIZE * GRID_SIZE_Y), BLACK);
        }

        DrawLine(main_pos.x, main_pos.y + (GRID_CELL_SIZE * r), main_pos.x + (GRID_CELL_SIZE * GRID_SIZE_X), main_pos.y + (GRID_CELL_SIZE * r), BLACK);
    }
}
