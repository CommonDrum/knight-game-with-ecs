#pragma once

#include <raylib.h>
#include <stdbool.h>
#include "game.h"

Vector2 GridCellCenter(const GameState* game, int col, int row);
bool    GridWorldToCell(const GameState* game, Vector2 world, int* outCol, int* outRow);
void    DrawGameGrid(GameState* game);
