#pragma once

#include <raylib.h>

#define BASE_W 1200
#define BASE_H 800

#define GRID_SIZE_X 10
#define GRID_SIZE_Y 6
#define GRID_CELL_SIZE 48
#define GRID_GAP 40
#define MAX_UNITS 60
#define SPRITE_FRAME_SIZE 192
#define ANIM_FPS 8

// Unit panel layout
#define PANEL_X 40
#define PANEL_Y 200
#define PANEL_BTN_W 100
#define PANEL_BTN_H 40
#define PANEL_BTN_GAP 10

typedef enum {
    NONE,
    SWORD,
    ARCHER,
} UnitType;

typedef enum {
    ANIM_IDLE,
    ANIM_RUN,
    ANIM_ATTACK,
} AnimState;

#define SWORD_DOTS 4
#define ARCHER_DOTS 3
#define HP_PER_DOT 3

// Combat
#define MOVE_SPEED 30.0f
#define SWORD_RANGE 50.0f
#define ARCHER_RANGE 150.0f
#define ATTACK_COOLDOWN 1.0f
#define SWORD_DMG 2
#define ARCHER_DMG 1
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
float GetRange(UnitType type);
int GetDmg(UnitType type);
void SpawnEnemies(void);
Texture2D GetUnitTexture(UnitType type, AnimState anim, int team);

// Units
extern Unit units[MAX_UNITS];
extern int unitCount;

// Placement grid (setup phase only)
extern UnitType placementGrid[GRID_SIZE_X][GRID_SIZE_Y];

// Pixel position of grids
extern int playerGridX, playerGridY;
extern int enemyGridX, enemyGridY;

// Hover state (-1 = not hovering)
extern int hoverCellX, hoverCellY;

extern bool state;
extern UnitType chosen;

// Mouse mapping for scaled rendering
extern float mouseOffsetX, mouseOffsetY, mouseScale;

// Animation
extern float animTimer;
extern int animFrame;

// Textures: [team] — idle/run/attack for each type
extern Texture2D texSwordIdle[2];
extern Texture2D texSwordRun[2];
extern Texture2D texSwordAttack[2];
extern Texture2D texArcherIdle[2];
extern Texture2D texArcherRun[2];
extern Texture2D texArcherAttack[2];
