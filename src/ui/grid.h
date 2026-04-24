#pragma once

#include <raylib.h>
#include "core/game.h"

extern UnitType basic_setup[GRID_SIZE_Y][GRID_SIZE_X];

bool check_overlap(Vector2 mouse, Vector2 cell);
void DrawGameGrid(int x, int y);
