#include "game.h"

int GetMaxHp(UnitType type)
{
    switch (type)
    {
    case SWORD:  return SWORD_DOTS * HP_PER_DOT;
    case ARCHER: return ARCHER_DOTS * HP_PER_DOT;
    default:     return 0;
    }
}

float GetRange(UnitType type)
{
    switch (type)
    {
    case SWORD:  return SWORD_RANGE;
    case ARCHER: return ARCHER_RANGE;
    default:     return 0;
    }
}

int GetDmg(UnitType type)
{
    switch (type)
    {
    case SWORD:  return SWORD_DMG;
    case ARCHER: return ARCHER_DMG;
    default:     return 0;
    }
}

Texture2D GetUnitTexture(UnitType type, AnimState anim, int team)
{
    if (type == SWORD)
    {
        switch (anim)
        {
        case ANIM_RUN:    return texSwordRun[team];
        case ANIM_ATTACK: return texSwordAttack[team];
        default:          return texSwordIdle[team];
        }
    }
    else
    {
        switch (anim)
        {
        case ANIM_RUN:    return texArcherRun[team];
        case ANIM_ATTACK: return texArcherAttack[team];
        default:          return texArcherIdle[team];
        }
    }
}

void SpawnEnemies(void)
{
    UnitType layout[] = {SWORD, ARCHER, SWORD, ARCHER, SWORD};
    int cols[]        = {2,     4,      5,     6,      8};
    int row = 3;

    for (int i = 0; i < 5; i++)
    {
        if (unitCount >= MAX_UNITS) break;
        Unit *u = &units[unitCount++];
        u->type = layout[i];
        u->hp = GetMaxHp(layout[i]);
        u->team = 1;
        u->attackTimer = 0;
        u->deathTimer = 0;
        u->anim = ANIM_IDLE;
        u->pos.x = enemyGridX + cols[i] * GRID_CELL_SIZE;
        u->pos.y = enemyGridY + row * GRID_CELL_SIZE;
    }
}

Unit units[MAX_UNITS] = {0};
int unitCount = 0;

UnitType placementGrid[GRID_SIZE_X][GRID_SIZE_Y] = {0};

int playerGridX, playerGridY;
int enemyGridX, enemyGridY;

int hoverCellX = -1, hoverCellY = -1;

bool state = false;
UnitType chosen = SWORD;

float mouseOffsetX, mouseOffsetY, mouseScale = 1.0f;

float animTimer = 0;
int animFrame = 0;

Texture2D texSwordIdle[2];
Texture2D texSwordRun[2];
Texture2D texSwordAttack[2];
Texture2D texArcherIdle[2];
Texture2D texArcherRun[2];
Texture2D texArcherAttack[2];
