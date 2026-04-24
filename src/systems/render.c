#include <raylib.h>
#include "systems/systems.h"
#include "core/ecs.h"
#include "core/masks.h"
#include "core/game.h"
#include "components/position.h"
#include "components/unit.h"

void render_system(int e)
{
    MASK_CHECK(e, MASK_POSITION | MASK_UNIT);

    Vector2 pos = position_c[e];
    bool enemy = (entities[e] & MASK_ENEMY) != 0;

    switch (unit_c[e])
    {
    case ARCHER:
    {
        Color c = enemy ? PURPLE : GREEN;
        DrawCircle(pos.x, pos.y, enemy ? 15 : ICON_SIZE / 4, c);
        break;
    }
    case SWORD:
    {
        Color c = enemy ? PURPLE : RED;
        DrawRectangle(pos.x - UNIT_SIZE / 2, pos.y - UNIT_SIZE / 2, UNIT_SIZE, UNIT_SIZE, c);
        break;
    }
    default:
        break;
    }
}
