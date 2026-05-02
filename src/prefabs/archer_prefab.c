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
         team);
    position_c[e]            = pos;
    unit_c[e]                = ARCHER;
    health_c[e]              = 60;
    damage_c[e]              = 1;
    range_c[e]               = 120.0f;
    speed_c[e]               = 1.2f;
    collision_c[e].radius    = 8.0f;
    sprite_c[e].texture      = archerSprite;
    return e;
}
