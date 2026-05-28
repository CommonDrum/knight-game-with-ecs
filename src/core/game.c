#include "core/game.h"

Vector2 highlightedField = {0, 0};

int screenWidth = 1920;
int screenHeight = 1080;

UnitType chosen = ARCHER;

Camera2D camera;

StateManager state_manager = {MENU, PLAY};

int enemy_count = 0;
int ally_count = 0;

Screen screen = SCREEN_MAIN_MENU;
Difficulty current_difficulty = DIFF_EASY;
int battles_completed_in_difficulty = 0;
int crew_knights = 0;
int crew_archers = 0;
int reward_picks_remaining = 0;
int map_pool[MAPS_PER_DIFFICULTY] = {1, 2, 3, 4, 5};
int map_pool_cursor = 0;
bool battle_active = false;
bool combat_running = false;
