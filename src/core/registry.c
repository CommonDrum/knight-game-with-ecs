#include "core/registry.h"
#include "systems/systems.h"
#include "core/ecs.h"

void systems_init(void)
{
    register_update(ai_system);
    register_update(collision_system);
    register_update(fight_system);
    register_update(health_system);
    register_draw(render_system);
    register_draw(healthbar_system);
}
