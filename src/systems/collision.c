#include <math.h>
#include "systems/systems.h"
#include "core/ecs.h"
#include "core/masks.h"
#include "components/components.h"

void collision_system(int e)
{

    if (state_manager.pause == PAUSE) return;
    MASK_CHECK(e, MASK_POSITION | MASK_COLLISION);

    Mask req = MASK_POSITION | MASK_COLLISION;
    for (int o = 0; o < entity_counter; o++)
    {
        if (o == e) continue;
        if ((entities[o] & req) != req) continue;

        float dx = position_c[e].x - position_c[o].x;
        float dy = position_c[e].y - position_c[o].y;
        float dist_sq = dx * dx + dy * dy;

        float min_dist = collision_c[e].radius + collision_c[o].radius;
        if (dist_sq >= min_dist * min_dist) continue;

        float dist = sqrtf(dist_sq);
        if (dist < 0.0001f)
        {
            position_c[e].x += 0.5f;
            continue;
        }

        float push = (min_dist - dist) * 0.5f;
        position_c[e].x += (dx / dist) * push;
        position_c[e].y += (dy / dist) * push;
    }
}
