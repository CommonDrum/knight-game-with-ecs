#pragma once

#include <raylib.h>
#include "unit.h"

#define ICON_SIZE 50
#define GRID_SIZE_X 10
#define GRID_SIZE_Y 6
#define GRID_CELL_SIZE 32
#define MAX_UNIT 32
#define UNIT_SIZE  16

Vector2 highlightedField = {0,0};

typedef enum
{
    START,
    STOP,
} State;

bool state = false;

const int screenWidth = 1200;
const int screenHeight = 800;

int unit_counter = 0;

UnitType chosen = ARCHER;

Unit allayUnits[MAX_UNIT];
Unit enemyUnits[MAX_UNIT];


Camera2D camera;
