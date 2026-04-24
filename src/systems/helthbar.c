#include "systems/systems.h"
#include "components/health.h"
#include "components/position.h"
#include "core/game.h"

#define MAX_HEALTH 100 // move this to health.h
#define BAR_SIZE 240

void healthbar_system(int e)
{
  MASK_CHECK(e, MASK_HEALTH | MASK_POSITION);
  Vector2 pos = position_c[e];
  float health = (float)health_c[e] / MAX_HEALTH;
  DrawRectangle(pos.x - UNIT_SIZE, pos.y - UNIT_SIZE / 2 - 10, BAR_SIZE * health, 5, RED);
}
