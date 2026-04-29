#include "prefabs/prefabs.h"
#include "components/components.h"
#include "core/masks.h"

Entity spawn_horseman(Vector2 pos, Mask team)
{
    Entity e = create_entity();
    add_component(e,
        MASK_POSITION | MASK_UNIT | MASK_HEALTH |
        MASK_DAMAGE | MASK_RANGE | MASK_SPEED | MASK_COLLISION | team);
    position_c[e]            = pos;
    unit_c[e]                = HORSE;
    health_c[e]              = 80;
    damage_c[e]              = 1.5;
    range_c[e]               = 20.0f;
    speed_c[e]               = 1.5f;
    collision_c[e].radius    = 8.0f;
    return e;
}
