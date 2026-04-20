#pragma once
#include <raylib.h>

typedef enum
{
    SWORD,
    ARCHER,
    NONE,
} UnitType;

typedef struct {
    Vector2 postion;
    Vector2 heading;
    UnitType type;
    int health;
} Unit;