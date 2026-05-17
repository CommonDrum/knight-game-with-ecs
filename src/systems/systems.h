#pragma once
#include <raylib.h>
#include "core/masks.h"
#include "core/game.h"
#include <raymath.h>

void healthbar_system(int e);
void health_system(int e);
void ai_system(int e);
void fight_system(int e);
void collision_system(int e);
void draw_grid_system(int e);
void input_system(void);
void sprite_system(int e);
void projectile_system(int e);
void draw_projectile_system(int e);
void shake_system(void);
void check_enemies_system(void);
extern Vector2 camera_base_offset;
