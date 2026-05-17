#include "systems/registry.h"
#include "systems/systems.h"
#include "core/ecs.h"

void systems_init(void)
{
    register_update(ai_system);
    register_update(collision_system);
    register_update(fight_system);
    register_update(projectile_system);
    register_update(health_system);

    register_draw(healthbar_system);
    register_draw(draw_grid_system);
    register_draw(sprite_system);
    register_draw(draw_projectile_system);

    register_global_system(input_system);
    register_global_system(shake_system);
    register_global_system(check_enemies_system);
}
