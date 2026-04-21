#include <stddef.h>
#include <raylib.h>
#include <raymath.h>
#include "game.h"
#include "unit.h"
#include "ai.h"

void ai()
{
    for (int a = 0; a < MAX_UNIT; a++)
    {
        Unit *ally = &allayUnits[a];
        Unit *closest_enemy = NULL;
        float distance = -1;
        for (int e = 0; e < MAX_UNIT; e++)
        {
            Unit *enemy = &enemyUnits[e];
            if (ally->type == NONE || enemy->type == NONE) continue;

            float ds = Vector2DistanceSqr(ally->postion, enemy->postion); //rename
            if (distance < 0 || ds < distance)
            {
                closest_enemy = enemy;
                distance = ds;
            }
        }
        if (closest_enemy)
        {
            ally->postion = Vector2MoveTowards(ally->postion, closest_enemy->postion, 1.f);
            closest_enemy->postion = Vector2MoveTowards(closest_enemy->postion, ally->postion, 1.f);
        }
    }
}
