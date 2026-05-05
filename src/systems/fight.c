#include "systems.h"

static Entity spawn_arrow(Vector2 origin, Entity target, int damage, Mask team)
{
  Entity p = create_entity();
  Vector2 to = Vector2Subtract(position_c[target], origin);
  float len = Vector2Length(to);
  Vector2 dir = (len > 0.0001f) ? Vector2Scale(to, 1.0f / len) : (Vector2){ 1, 0 };

  add_component(p, MASK_POSITION | MASK_PROJECTILE);
  position_c[p] = origin;
  projectile_c[p] = (Projectile){
    .target   = target,
    .dir      = dir,
    .speed    = 320.0f,
    .damage   = damage,
    .team     = team,
    .lifetime = 2.0f,
  };
  return p;
}

void fight_system(int e)
{
  if (state_manager.pause == PAUSE) return;
  MASK_CHECK(e, MASK_POSITION | MASK_DAMAGE | MASK_RANGE | MASK_COOLDOWN);

  cooldown_c[e].remaining -= GetFrameTime();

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

  if (cooldown_c[e].remaining > 0.0f)
    return;

  float r = range_c[e];
  if (best > r * r)
    return;

  cooldown_c[e].remaining = cooldown_c[e].interval;

  bool ranged = (entities[e] & MASK_UNIT) &&
                (unit_c[e] == ARCHER || unit_c[e] == CROSSBOW);

  if (ranged)
  {
    spawn_arrow(position_c[e], (Entity)closest, damage_c[e], team);
  }
  else
  {
    health_c[closest] -= damage_c[e];
    trigger_hit_flash((Entity)closest);
    trigger_shake(3.0f);
  }
}
