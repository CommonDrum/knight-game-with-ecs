#include "game.h"

Vector2 highlightedField = {0,0};

bool state = false;

const int screenWidth = 1200;
const int screenHeight = 800;

int unit_counter = 0;

UnitType chosen = ARCHER;

Unit allayUnits[MAX_UNIT];
Unit enemyUnits[MAX_UNIT];


Camera2D camera;
