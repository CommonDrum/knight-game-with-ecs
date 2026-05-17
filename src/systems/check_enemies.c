
#include "core/ecs.h"
#include "core/masks.h"
#include "systems/systems.h"
#include "core/game.h"


void check_enemies_system(void)
{
    enemy_count = 0;
    for (int i = 0; i < entity_counter; i++)
    {
        if ((entities[i] & MASK_ENEMY) == MASK_ENEMY)
        {
            enemy_count++;
        }
    }
}
