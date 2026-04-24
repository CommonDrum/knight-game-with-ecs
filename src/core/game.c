#include "core/game.h"

Vector2 highlightedField = {0, 0};

bool state = false;

const int screenWidth = 1200;
const int screenHeight = 800;

UnitType chosen = ARCHER;

Camera2D camera;
