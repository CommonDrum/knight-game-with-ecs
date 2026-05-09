#pragma once
#include <stdint.h>

#define MASK_POSITION (1ULL << 0)
#define MASK_UNIT     (1ULL << 1)
#define MASK_HEALTH   (1ULL << 2)
#define MASK_ALLY     (1ULL << 3)
#define MASK_ENEMY    (1ULL << 4)
#define MASK_DAMAGE   (1ULL << 5)
#define MASK_RANGE    (1ULL << 6)
#define MASK_SPEED    (1ULL << 7)
#define MASK_COLLISION (1ULL << 8)
#define MASK_GRID     (1ULL << 9)
#define MASK_SPRITE     (1ULL << 10)
#define MASK_COOLDOWN   (1ULL << 11)
#define MASK_PROJECTILE (1ULL << 12)
#define MASK_PLAYER (1ULL << 13)
