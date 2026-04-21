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
    UnitType type;
} Unit;

typedef struct {
    int health;
}UnitAttributes;
 
UnitAttributes GetAttributes(UnitType);