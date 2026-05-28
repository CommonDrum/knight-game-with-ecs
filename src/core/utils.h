#pragma once
#include "core/game.h"
#include <stdio.h>

extern bool edit_mode;

extern void load_map(char[]);
extern void save_map(char[]);

const char* difficulty_prefix(Difficulty d);
void shuffle_map_pool(void);
void load_next_battle_map(void);
void collect_survivors_into_crew(void);
void start_battle(void);
