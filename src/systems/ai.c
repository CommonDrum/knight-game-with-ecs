#include <raylib.h>
#include <raymath.h>
#include "systems.h"
#include "core/ecs.h"
#include "core/masks.h"
#include "components/position.h"

#define ENEMY_REQ (MASK_POSITION | MASK_ENEMY)

void ai_system(int e)
{
    MASK_CHECK(e, MASK_POSITION | MASK_ALLY);

    int closest = -1;
    float best = -1.0f;
    for (int t = 0; t < entity_counter; t++)
    {
        if ((entities[t] & ENEMY_REQ) != ENEMY_REQ)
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

    position_c[e] = Vector2MoveTowards(position_c[e], position_c[closest], 1.0f);
    position_c[closest] = Vector2MoveTowards(position_c[closest], position_c[e], 1.0f);
}
