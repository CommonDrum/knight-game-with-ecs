#include <math.h>
#include "game.h"
#include "ai.h"

static float Dist(Vector2 a, Vector2 b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

static int FindNearest(int idx)
{
    int best = -1;
    float bestDist = 1e9f;
    int myTeam = units[idx].team;

    for (int i = 0; i < unitCount; i++)
    {
        if (i == idx) continue;
        if (units[i].team == myTeam) continue;
        if (units[i].hp <= 0) continue;

        float d = Dist(units[idx].pos, units[i].pos);
        if (d < bestDist)
        {
            bestDist = d;
            best = i;
        }
    }
    return best;
}

void ai(void)
{
    float dt = GetFrameTime();

    for (int i = 0; i < unitCount; i++)
    {
        Unit *u = &units[i];

        if (u->hp <= 0)
        {
            u->deathTimer += dt;
            continue;
        }

        int target = FindNearest(i);
        if (target < 0)
        {
            u->anim = ANIM_IDLE;
            continue;
        }

        float dist = Dist(u->pos, units[target].pos);
        float range = GetRange(u->type);

        if (dist > range)
        {
            // Move toward target
            float dx = units[target].pos.x - u->pos.x;
            float dy = units[target].pos.y - u->pos.y;
            float len = sqrtf(dx * dx + dy * dy);
            if (len > 0)
            {
                u->pos.x += (dx / len) * MOVE_SPEED * dt;
                u->pos.y += (dy / len) * MOVE_SPEED * dt;
            }
            u->anim = ANIM_RUN;
        }
        else
        {
            u->attackTimer -= dt;
            if (u->attackTimer <= 0)
            {
                units[target].hp -= GetDmg(u->type);
                u->attackTimer = ATTACK_COOLDOWN;
            }
            u->anim = ANIM_ATTACK;
        }
    }

    // Remove units that finished lingering
    for (int i = unitCount - 1; i >= 0; i--)
    {
        if (units[i].hp <= 0 && units[i].deathTimer >= DEATH_LINGER)
        {
            units[i] = units[unitCount - 1];
            unitCount--;
        }
    }
}
