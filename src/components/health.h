#pragma once
#include "stdint.h"
#include "game.h"

typedef int Health;

extern uint64_t health_m;

extern Health health_c[MAX_ENTITIES];

void health_system(int e);
