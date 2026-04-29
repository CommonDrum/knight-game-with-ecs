#include "core/game.h"

Vector2 highlightedField = {0, 0};

MainState state = PAUSE;

const int screenWidth = 1920;
const int screenHeight = 1080;

UnitType chosen = ARCHER;

Camera2D camera;
