#include "components/unit.h"
#include "components/position.h"
#include "components/health.h"
#include "core/masks.h"

UnitType unit_c[MAX_ENT];

UnitAttributes GetAttributes(UnitType type)
{
    switch (type) {
    case SWORD:  return (UnitAttributes){10};
    case ARCHER: return (UnitAttributes){10};
    default:     return (UnitAttributes){0};
    }
}

static Entity spawn_unit(Vector2 pos, UnitType type, Mask team)
{
    Entity e = create_entity();
    add_component(e, MASK_POSITION | MASK_UNIT | MASK_HEALTH | team);
    position_c[e] = pos;
    unit_c[e] = type;
    health_c[e] = GetAttributes(type).health;
    return e;
}

Entity spawn_ally(Vector2 pos, UnitType type)
{
    return spawn_unit(pos, type, MASK_ALLY);
}

Entity spawn_enemy(Vector2 pos, UnitType type)
{
    return spawn_unit(pos, type, MASK_ENEMY);
}
