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
  KNIGHT,
  ARCHER,
  HORSE,
  CROSSBOW,
  PIKE,
  NONE,
} UnitType;

extern UnitType unit_c[MAX_ENT];


typedef struct {Texture2D texture;} Sprite;
extern Sprite sprite_c[MAX_ENT];

typedef struct { float interval; float remaining; } Cooldown;
extern Cooldown cooldown_c[MAX_ENT];

typedef struct {
  Entity target;
  Vector2 dir;
  float speed;
  int damage;
  Mask team;
  float lifetime;
} Projectile;
extern Projectile projectile_c[MAX_ENT];

extern float flash_c[MAX_ENT];
extern Health max_health_c[MAX_ENT];

void trigger_hit_flash(Entity e);
void trigger_shake(float magnitude);
