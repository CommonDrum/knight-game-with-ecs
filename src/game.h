#pragma once

#include <raylib.h>
#include <stdbool.h>
#include "unit.h"

#define SCREEN_WIDTH    1200
#define SCREEN_HEIGHT   800
#define ICON_SIZE       50
#define UNIT_SIZE       16
#define MAX_UNITS       32
#define GRID_SIZE_X     10
#define GRID_SIZE_Y     6
#define GRID_CELL_SIZE  32

typedef struct
{
    Camera2D camera;

    Vector2  gridOrigin;
    Vector2  highlightedCell;
    bool     hasHighlight;

    UnitType selectedUnitType;
    int      allyCount;
    Unit     allyUnits[MAX_UNITS];
    int      enemyCount;
    Unit     enemyUnits[MAX_UNITS];
} GameState;

extern GameState game;

void InitGame(void);
