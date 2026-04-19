#pragma once

#include <raylib.h>

#define BASE_W 1200
#define BASE_H 800

#define GRID_SIZE_X 10
#define GRID_SIZE_Y 6
#define GRID_CELL_SIZE 48
#define GRID_GAP 40
#define MAX_UNITS 120
#define ANIM_FPS 8

// Unit panel layout
#define PANEL_X 40
#define PANEL_Y 150
#define PANEL_BTN_W 100
#define PANEL_BTN_H 32
#define PANEL_BTN_GAP 6

typedef enum {
    NONE,
    SWORD,
    ARCHER,
    LANCER,
    PAWN,
} UnitType;

typedef enum {
    ANIM_IDLE,
    ANIM_RUN,
    ANIM_ATTACK,
} AnimState;

#define HP_PER_DOT 3

// Combat
#define MOVE_SPEED 30.0f
#define ATTACK_COOLDOWN 1.0f
#define DEATH_LINGER 0.5f

typedef struct {
    UnitType type;
    int hp;
    Vector2 pos;
    int team; // 0 = player, 1 = enemy
    float attackTimer;
    float deathTimer;
    AnimState anim;
} Unit;

int GetMaxHp(UnitType type);
int GetDots(UnitType type);
float GetRange(UnitType type);
int GetDmg(UnitType type);
Texture2D GetUnitTexture(UnitType type, AnimState anim, int team);

// Units
extern Unit units[MAX_UNITS];
extern int unitCount;

// Placement grids (setup phase only)
extern UnitType playerPlacement[GRID_SIZE_X][GRID_SIZE_Y];
extern UnitType enemyPlacement[GRID_SIZE_X][GRID_SIZE_Y];

// Pixel position of grids
extern int playerGridX, playerGridY;
extern int enemyGridX, enemyGridY;

// Hover state (-1 = not hovering)
extern int hoverCellX, hoverCellY;
extern int hoverTeam; // 0 = player, 1 = enemy, -1 = none

extern bool state;
extern UnitType chosen;

// Mouse mapping for scaled rendering
extern float mouseOffsetX, mouseOffsetY, mouseScale;

// Animation
extern float animTimer;
extern int animFrame;

// Textures: [team] for each type/anim
extern Texture2D texSwordIdle[2], texSwordRun[2], texSwordAttack[2];
extern Texture2D texArcherIdle[2], texArcherRun[2], texArcherAttack[2];
extern Texture2D texLancerIdle[2], texLancerRun[2], texLancerAttack[2];
extern Texture2D texPawnIdle[2], texPawnRun[2], texPawnAttack[2];
