#include "grid.h"

Vector2 GridCellCenter(const GameState* game, int col, int row)
{
    return (Vector2){
        game->gridOrigin.x + col * GRID_CELL_SIZE + GRID_CELL_SIZE / 2.0f,
        game->gridOrigin.y + row * GRID_CELL_SIZE + GRID_CELL_SIZE / 2.0f,
    };
}

bool GridWorldToCell(const GameState* game, Vector2 world, int* outCol, int* outRow)
{
    float dx = world.x - game->gridOrigin.x;
    float dy = world.y - game->gridOrigin.y;
    if (dx < 0 || dy < 0) return false;

    int col = (int)(dx / GRID_CELL_SIZE);
    int row = (int)(dy / GRID_CELL_SIZE);
    if (col >= GRID_SIZE_X || row >= GRID_SIZE_Y) return false;

    if (outCol) *outCol = col;
    if (outRow) *outRow = row;
    return true;
}

void DrawGameGrid(GameState* game)
{
    const float ox = game->gridOrigin.x;
    const float oy = game->gridOrigin.y;
    const float w  = GRID_SIZE_X * GRID_CELL_SIZE;
    const float h  = GRID_SIZE_Y * GRID_CELL_SIZE;

    for (int c = 0; c <= GRID_SIZE_X; c++)
    {
        float x = ox + c * GRID_CELL_SIZE;
        DrawLine(x, oy, x, oy + h, BLACK);
    }
    for (int r = 0; r <= GRID_SIZE_Y; r++)
    {
        float y = oy + r * GRID_CELL_SIZE;
        DrawLine(ox, y, ox + w, y, BLACK);
    }

    Vector2 mouse = GetScreenToWorld2D(GetMousePosition(), game->camera);
    int     col, row;
    if (GridWorldToCell(game, mouse, &col, &row))
    {
        game->highlightedCell = GridCellCenter(game, col, row);
        game->hasHighlight    = true;
        DrawCircle((int)game->highlightedCell.x, (int)game->highlightedCell.y, 10, BLACK);
    }
    else
    {
        game->hasHighlight = false;
    }
}
