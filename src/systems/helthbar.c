#include "systems/systems.h"
#include "components/components.h"
#include "core/game.h"

#define BAR_SIZE 40

void healthbar_system(int e)
{
  MASK_CHECK(e, MASK_HEALTH | MASK_POSITION);
  if (max_health_c[e] <= 0) return;
  Vector2 pos = position_c[e];
  float ratio = (float)health_c[e] / (float)max_health_c[e];
  if (ratio < 0) ratio = 0;
  if (ratio > 1) ratio = 1;
  DrawRectangle(pos.x - UNIT_SIZE / 2, pos.y - UNIT_SIZE / 2 - 10, BAR_SIZE * ratio, 5, RED);
}
