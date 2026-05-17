#pragma once

#include <raylib.h>
#include "components/components.h"
#include "core/state.h"

#define ICON_SIZE 50
#define GRID_SIZE_X 24
#define GRID_SIZE_Y 10
#define GRID_CELL_SIZE 32
#define UNIT_SIZE 32
#define UNIT_SCALE 1.8f

extern Vector2 highlightedField;

extern int screenWidth;
extern int screenHeight;

extern UnitType chosen;

extern Camera2D camera;

extern StateManager state_manager;

extern int enemy_count;
