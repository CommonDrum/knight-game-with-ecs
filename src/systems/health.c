#include "systems/systems.h"
#include "components/components.h"
#include "core/ecs.h"
#include "core/masks.h"

void health_system(int e)
{
    MASK_CHECK(e, MASK_HEALTH);
    if (health_c[e] <= 0)
        destroy_entity(e);
}
