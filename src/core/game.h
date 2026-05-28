#pragma once

#include <raylib.h>
#include <stdbool.h>
#include "components/components.h"
#include "core/state.h"

#define ICON_SIZE 50
#define GRID_SIZE_X 24
#define GRID_SIZE_Y 10
#define GRID_CELL_SIZE 32
#define UNIT_SIZE 32
#define UNIT_SCALE 1.8f

#define BATTLES_PER_DIFFICULTY 4
#define MAPS_PER_DIFFICULTY 5

extern Vector2 highlightedField;

extern int screenWidth;
extern int screenHeight;

extern UnitType chosen;

extern Camera2D camera;

extern StateManager state_manager;

extern int enemy_count;
extern int ally_count;

extern Screen screen;
extern Difficulty current_difficulty;
extern int battles_completed_in_difficulty;
extern int crew_knights;
extern int crew_archers;
extern int reward_picks_remaining;
extern int map_pool[MAPS_PER_DIFFICULTY];
extern int map_pool_cursor;
extern bool battle_active;
extern bool combat_running;
