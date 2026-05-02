#include "core/game.h"

Vector2 highlightedField = {0, 0};

MainState state = PAUSE;

int screenWidth = 1920;
int screenHeight = 1080;

UnitType chosen = ARCHER;

Camera2D camera;
