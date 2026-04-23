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

typedef enum
{
    SCREEN_GAMEPLAY,
} GameScreen;

typedef struct
{
    Camera2D   camera;
    GameScreen currentScreen;

    Vector2    gridOrigin;       // world-space top-left of the grid
    Vector2    highlightedCell;  // world-space center of the cell under the mouse
    bool       hasHighlight;     // true while the mouse is over a valid cell

    UnitType   selectedUnitType;
    int        allyCount;
    Unit       allyUnits[MAX_UNITS];
    int        enemyCount;
    Unit       enemyUnits[MAX_UNITS];
} GameState;

void InitGame(GameState* game);
void ShutdownGame(GameState* game);
