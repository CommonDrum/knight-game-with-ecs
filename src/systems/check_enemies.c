
#include "core/ecs.h"
#include "core/masks.h"
#include "systems/systems.h"
#include "core/game.h"


void check_enemies_system(void)
{
    enemy_count = 0;
    ally_count = 0;
    Mask unit = MASK_UNIT;
    for (int i = 0; i < entity_counter; i++)
    {
        if ((entities[i] & unit) != unit) continue;
        if (entities[i] & MASK_ENEMY) enemy_count++;
        if (entities[i] & MASK_ALLY)  ally_count++;
    }
}
