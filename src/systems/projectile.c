#include "systems.h"

#define ARROW_HIT_RADIUS 10.0f

void projectile_system(int e)
{
  if (state_manager.pause == PAUSE) return;
  MASK_CHECK(e, MASK_POSITION | MASK_PROJECTILE);

  float dt = GetFrameTime();
  Projectile *p = &projectile_c[e];

  Mask enemy_team = (p->team == MASK_ALLY) ? MASK_ENEMY : MASK_ALLY;
  Mask target_req = MASK_POSITION | MASK_HEALTH | enemy_team;

  bool target_alive = (p->target < (Entity)entity_counter) &&
                      ((entities[p->target] & target_req) == target_req);

  if (target_alive)
  {
    Vector2 to = Vector2Subtract(position_c[p->target], position_c[e]);
    float len = Vector2Length(to);
    if (len > 0.0001f)
      p->dir = Vector2Scale(to, 1.0f / len);
  }

  position_c[e] = Vector2Add(position_c[e], Vector2Scale(p->dir, p->speed * dt));
  p->lifetime -= dt;

  if (target_alive)
  {
    float d = Vector2Distance(position_c[e], position_c[p->target]);
    float hit = ARROW_HIT_RADIUS;
    if ((entities[p->target] & MASK_COLLISION) == MASK_COLLISION)
      hit = collision_c[p->target].radius + 4.0f;

    if (d <= hit)
    {
      health_c[p->target] -= p->damage;
      trigger_hit_flash(p->target);
      trigger_shake(2.0f);
      destroy_entity(e);
      return;
    }
  }

  if (p->lifetime <= 0.0f)
    destroy_entity(e);
}

void draw_projectile_system(int e)
{
  MASK_CHECK(e, MASK_POSITION | MASK_PROJECTILE);
  Projectile *p = &projectile_c[e];
  Vector2 head = position_c[e];
  Vector2 tail = Vector2Subtract(head, Vector2Scale(p->dir, 12.0f));
  DrawLineEx(tail, head, 2.0f, (Color){ 60, 40, 20, 255 });
  DrawCircleV(head, 1.5f, (Color){ 200, 180, 120, 255 });
}
