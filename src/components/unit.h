#pragma once
#include <raylib.h>
#include "core/ecs.h"

typedef enum
{
    SWORD,
    ARCHER,
    NONE,
} UnitType;

typedef struct {
    int health;
} UnitAttributes;

extern UnitType unit_c[MAX_ENT];

UnitAttributes GetAttributes(UnitType type);

Entity spawn_ally(Vector2 pos, UnitType type);
Entity spawn_enemy(Vector2 pos, UnitType type);
