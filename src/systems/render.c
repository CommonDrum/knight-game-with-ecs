#include "render.h"

void draw_enemies()
{
    for (int u = 0; u < MAX_UNIT; u++)
    {
        if (enemyUnits[u].type != NONE)
        {
            Vector2 pos = enemyUnits[u].postion;
            DrawCircle(pos.x, pos.y, 15, PURPLE);
        }
    }
}