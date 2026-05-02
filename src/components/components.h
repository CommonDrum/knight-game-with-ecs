#pragma once
#include <raylib.h>
#include "core/ecs.h"

extern Vector2 position_c[MAX_ENT];

typedef int Health;
extern Health health_c[MAX_ENT];

typedef int Damage;
extern Damage damage_c[MAX_ENT];

typedef float Range;
extern Range range_c[MAX_ENT];

typedef float Speed;
extern Speed speed_c[MAX_ENT];

typedef float Grid;
extern Grid grid_c[MAX_ENT];

typedef struct { float radius; } Collision;
extern Collision collision_c[MAX_ENT];

typedef enum
{
  SWORD,
  ARCHER,
  HORSE,
  CROSSBOW,
  PIKE,
  NONE,
} UnitType;

extern UnitType unit_c[MAX_ENT];


typedef struct {Texture2D texture;} Sprite;
extern Sprite sprite_c[MAX_ENT];
