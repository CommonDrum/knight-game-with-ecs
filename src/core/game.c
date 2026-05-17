#include "core/game.h"

Vector2 highlightedField = {0, 0};

int screenWidth = 1920;
int screenHeight = 1080;

UnitType chosen = ARCHER;

Camera2D camera;

StateManager state_manager = {MENU, PAUSE};

int enemy_count = 0;
