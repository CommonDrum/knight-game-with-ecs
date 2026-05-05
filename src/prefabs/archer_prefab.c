#include "prefabs/prefabs.h"
#include "components/components.h"
#include "core/masks.h"
#include "core/assets.h"

Entity spawn_archer(Vector2 pos, Mask team)
{
    Entity e = create_entity();
    add_component(e,
        MASK_POSITION |
        MASK_UNIT |
        MASK_HEALTH |
        MASK_DAMAGE |
        MASK_RANGE |
        MASK_SPEED |
        MASK_COLLISION|
        MASK_SPRITE|
        MASK_COOLDOWN|
         team);
    position_c[e]            = pos;
    unit_c[e]                = ARCHER;
    health_c[e]              = 50;
    max_health_c[e]          = 50;
    damage_c[e]              = 6;
    range_c[e]               = 90.0f;
    speed_c[e]               = 1.2f;
    collision_c[e].radius    = 8.0f;
    sprite_c[e].texture      = archerSprite;
    cooldown_c[e]            = (Cooldown){ .interval = 1.4f, .remaining = 0.0f };
    return e;
}
