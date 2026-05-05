#include <raylib.h>
#include "systems/systems.h"
#include "core/ecs.h"
#include "core/masks.h"
#include "components/components.h"

void ai_system(int e)
{
    if (state_manager.pause == PAUSE) return;
    MASK_CHECK(e, MASK_POSITION | MASK_SPEED | MASK_RANGE);

    Mask team = entities[e] & (MASK_ALLY | MASK_ENEMY);
    if (team == 0)
        return;

    Mask target_req = MASK_POSITION | (team == MASK_ALLY ? MASK_ENEMY : MASK_ALLY);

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
    if (best > r * r)
    {
        position_c[e] = Vector2MoveTowards(position_c[e], position_c[closest], speed_c[e]);
    }
}
