#include "prefabs/prefabs.h"
#include "components/components.h"
#include "core/masks.h"

Entity spawn_crossbow(Vector2 pos, Mask team)
{
    Entity e = create_entity();
    add_component(e,
        MASK_POSITION | MASK_UNIT | MASK_HEALTH |
        MASK_DAMAGE | MASK_RANGE | MASK_SPEED | MASK_COLLISION |
        MASK_COOLDOWN | team);
    position_c[e]            = pos;
    unit_c[e]                = CROSSBOW;
    health_c[e]              = 50;
    max_health_c[e]          = 50;
    damage_c[e]              = 10;
    range_c[e]               = 100.0f;
    speed_c[e]               = 1.0f;
    collision_c[e].radius    = 8.0f;
    cooldown_c[e]            = (Cooldown){ .interval = 2.0f, .remaining = 0.0f };
    return e;
}
