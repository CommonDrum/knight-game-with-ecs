#include "prefabs/prefabs.h"
#include "components/components.h"
#include "core/masks.h"
#include "core/assets.h"

Entity spawn_knight(Vector2 pos, Mask team)
{
    Entity e = create_entity();
    add_component(e,
        MASK_POSITION | MASK_UNIT | MASK_HEALTH |
        MASK_DAMAGE | MASK_RANGE | MASK_SPEED | MASK_COLLISION |
        MASK_SPRITE | MASK_COOLDOWN | team);
    position_c[e]            = pos;
    unit_c[e]                = KNIGHT;
    health_c[e]              = 140;
    max_health_c[e]          = 140;
    damage_c[e]              = 18;
    range_c[e]               = 28.0f;
    speed_c[e]               = 1.0f;
    collision_c[e].radius    = 10.0f;
    sprite_c[e].texture      = knightSprite;
    cooldown_c[e]            = (Cooldown){ .interval = 0.9f, .remaining = 0.0f };
    return e;
}
