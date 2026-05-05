#include "components/components.h"

float flash_c[MAX_ENT];

void trigger_hit_flash(Entity e)
{
    flash_c[e] = 0.15f;
}
