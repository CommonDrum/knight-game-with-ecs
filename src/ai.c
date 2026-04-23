#include <stddef.h>
#include <raylib.h>
#include <raymath.h>
#include "ai.h"
#include "game.h"

void UpdateAI(void)
{
    for (int a = 0; a < game.allyCount; a++)
    {
        Unit* ally = &game.allyUnits[a];
        if (ally->type == UNIT_NONE) continue;

        Unit* closestEnemy = NULL;
        float closestDist  = -1;

        for (int e = 0; e < game.enemyCount; e++)
        {
            Unit* enemy = &game.enemyUnits[e];
            if (enemy->type == UNIT_NONE) continue;

            float dist = Vector2DistanceSqr(ally->position, enemy->position);
            if (closestDist < 0 || dist < closestDist)
            {
                closestEnemy = enemy;
                closestDist  = dist;
            }
        }

        if (closestEnemy)
        {
            ally->position = Vector2MoveTowards(ally->position, closestEnemy->position, 1.0f);
        }
    }
}
