#include "core/registry.h"
#include "systems/health.h"
#include "systems/ai.h"
#include "systems/render.h"
#include "core/ecs.h"

void systems_init(void)
{
    register_update(health_system);
    register_update(ai_system);
    register_draw(render_system);
}
