#pragma once

#include <raylib.h>
#include "components/components.h"

#define ICON_SIZE 50
#define GRID_SIZE_X 10
#define GRID_SIZE_Y 6
#define GRID_CELL_SIZE 64
#define UNIT_SIZE 32
#define UNIT_SCALE 2.0f

typedef enum
{
    PLAY,
    PAUSE,
} MainState;

extern Vector2 highlightedField;

extern MainState state;

extern int screenWidth;
extern int screenHeight;

extern UnitType chosen;

extern Camera2D camera;
