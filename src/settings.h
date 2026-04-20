#pragma once

#include <raylib.h>

#define ICON_SIZE 50
#define GRID_SIZE_X 10
#define GRID_SIZE_Y 6
#define GRID_CELL_SIZE 32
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

typedef enum
{
    SWORD,
    ARCHER,
    NONE,
} UnitType;

UnitType chosen = ARCHER;

typedef struct{
    UnitType type;
    Vector2 pos;
}Unit;

Unit units[10];

Camera2D camera;
