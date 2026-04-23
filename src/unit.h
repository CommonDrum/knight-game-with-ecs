#pragma once
#include <raylib.h>

typedef enum
{
    UNIT_NONE = 0,
    UNIT_SWORD,
    UNIT_ARCHER,
} UnitType;

typedef struct
{
    Vector2  position;
    UnitType type;
} Unit;

typedef struct
{
    int health;
} UnitAttributes;

UnitAttributes GetUnitAttributes(UnitType type);
