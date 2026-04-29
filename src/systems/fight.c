#include "systems.h"

void fight_system(int e)
{
  if (state == PAUSE) return;
  MASK_CHECK(e, MASK_POSITION | MASK_DAMAGE | MASK_RANGE);

  Mask team = entities[e] & (MASK_ALLY | MASK_ENEMY);
  if (team == 0)
    return;

  Mask target_req = MASK_POSITION | MASK_HEALTH | (team == MASK_ALLY ? MASK_ENEMY : MASK_ALLY);

  int closest = -1;
  float best = -1.0f;
  for (int t = 0; t < entity_counter; t++)
  {
    if ((entities[t] & target_req) != target_req)
      continue;
    float d = Vector2DistanceSqr(position_c[e], position_c[t]);
    if (closest < 0 || d < best)
    {
      closest = t;
      best = d;
    }
  }
  if (closest < 0)
    return;

  float r = range_c[e];
  if (best > 0 && best <= r * r)
  {
    health_c[closest] -= damage_c[e];
  }
}
