#pragma once

#include <raylib.h>
#include "unit.h"
#include "stdint.h"

#define MAX_ENTITIES 10000
#define ICON_SIZE 50
#define GRID_SIZE_X 10
#define GRID_SIZE_Y 6
#define GRID_CELL_SIZE 32
#define MAX_UNIT 32
#define UNIT_SIZE  16

typedef enum
{
    START,
    STOP,
} State;

extern Vector2 highlightedField;

extern bool state;

extern const int screenWidth;
extern const int screenHeight;

extern int unit_counter;

extern UnitType chosen;

extern Unit allayUnits[MAX_UNIT];
extern Unit enemyUnits[MAX_UNIT];


extern Camera2D camera;
