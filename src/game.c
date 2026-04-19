#include "game.h"

int GetMaxHp(UnitType type) { return GetDots(type) * HP_PER_DOT; }

int GetDots(UnitType type)
{
    switch (type)
    {
    case SWORD:  return 4;
    case ARCHER: return 3;
    case LANCER: return 2;
    case PAWN:   return 1;
    default:     return 0;
    }
}

float GetRange(UnitType type)
{
    switch (type)
    {
    case SWORD:  return 50.0f;
    case ARCHER: return 150.0f;
    case LANCER: return 120.0f;
    case PAWN:   return 50.0f;
    default:     return 0;
    }
}

int GetDmg(UnitType type)
{
    switch (type)
    {
    case SWORD:  return 2;
    case ARCHER: return 1;
    case LANCER: return 3;
    case PAWN:   return 1;
    default:     return 0;
    }
}

Texture2D GetUnitTexture(UnitType type, AnimState anim, int team)
{
    switch (type)
    {
    case SWORD:
        if (anim == ANIM_RUN) return texSwordRun[team];
        if (anim == ANIM_ATTACK) return texSwordAttack[team];
        return texSwordIdle[team];
    case ARCHER:
        if (anim == ANIM_RUN) return texArcherRun[team];
        if (anim == ANIM_ATTACK) return texArcherAttack[team];
        return texArcherIdle[team];
    case LANCER:
        if (anim == ANIM_RUN) return texLancerRun[team];
        if (anim == ANIM_ATTACK) return texLancerAttack[team];
        return texLancerIdle[team];
    case PAWN:
        if (anim == ANIM_RUN) return texPawnRun[team];
        if (anim == ANIM_ATTACK) return texPawnAttack[team];
        return texPawnIdle[team];
    default:
        return texSwordIdle[team];
    }
}

Unit units[MAX_UNITS] = {0};
int unitCount = 0;

UnitType playerPlacement[GRID_SIZE_X][GRID_SIZE_Y] = {0};
UnitType enemyPlacement[GRID_SIZE_X][GRID_SIZE_Y] = {0};

int playerGridX, playerGridY;
int enemyGridX, enemyGridY;

int hoverCellX = -1, hoverCellY = -1;
int hoverTeam = -1;

bool state = false;
UnitType chosen = SWORD;

float mouseOffsetX, mouseOffsetY, mouseScale = 1.0f;

float animTimer = 0;
int animFrame = 0;

Texture2D texSwordIdle[2], texSwordRun[2], texSwordAttack[2];
Texture2D texArcherIdle[2], texArcherRun[2], texArcherAttack[2];
Texture2D texLancerIdle[2], texLancerRun[2], texLancerAttack[2];
Texture2D texPawnIdle[2], texPawnRun[2], texPawnAttack[2];
