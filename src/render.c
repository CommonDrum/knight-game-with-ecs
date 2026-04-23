#include <raylib.h>
#include "render.h"
#include "game.h"

static void DrawUnit(const Unit* unit)
{
    switch (unit->type)
    {
        case UNIT_ARCHER:
            DrawCircle((int)unit->position.x, (int)unit->position.y, ICON_SIZE / 4, GREEN);
            break;
        case UNIT_SWORD:
            DrawRectangle((int)(unit->position.x - UNIT_SIZE / 2.0f),
                          (int)(unit->position.y - UNIT_SIZE / 2.0f),
                          UNIT_SIZE, UNIT_SIZE, RED);
            break;
        case UNIT_NONE:
        default:
            break;
    }
}

static void DrawSelectedIcon(void)
{
    switch (game.selectedUnitType)
    {
        case UNIT_SWORD:
            DrawRectangle(ICON_SIZE, ICON_SIZE, ICON_SIZE / 2, ICON_SIZE / 2, RED);
            break;
        case UNIT_ARCHER:
            DrawCircle(ICON_SIZE, ICON_SIZE, ICON_SIZE / 4, GREEN);
            break;
        case UNIT_NONE:
        default:
            break;
    }
}

void DrawUnits(void)
{
    for (int i = 0; i < game.allyCount; i++)
    {
        DrawUnit(&game.allyUnits[i]);
    }
    for (int i = 0; i < game.enemyCount; i++)
    {
        const Unit* enemy = &game.enemyUnits[i];
        if (enemy->type == UNIT_NONE) continue;
        DrawCircle((int)enemy->position.x, (int)enemy->position.y, 15, PURPLE);
    }
    DrawSelectedIcon();
}
