#include <stdlib.h>
#include "systems.h"

static float shake_amount = 0.0f;
static Vector2 shake_offset = { 0, 0 };
Vector2 camera_base_offset = { 0, 0 };

void trigger_shake(float magnitude)
{
  if (magnitude > shake_amount) shake_amount = magnitude;
}

static float frand(void)
{
  return ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
}

void shake_system(void)
{
  if (shake_amount > 0.01f)
  {
    shake_offset.x = frand() * shake_amount;
    shake_offset.y = frand() * shake_amount;
    shake_amount *= 0.85f;
  }
  else
  {
    shake_amount = 0.0f;
    shake_offset = (Vector2){ 0, 0 };
  }
  camera.offset = (Vector2){ camera_base_offset.x + shake_offset.x,
                              camera_base_offset.y + shake_offset.y };
}
