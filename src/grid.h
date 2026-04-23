#pragma once

#include <raylib.h>
#include <stdbool.h>

Vector2 GridCellCenter(int col, int row);
bool    GridWorldToCell(Vector2 world, int* outCol, int* outRow);
void    DrawGameGrid(void);
