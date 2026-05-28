#pragma once
#include <stdint.h>
#include <stdio.h>
#include "core/masks.h"

#define MAX_ENT 10000
#define MAX_COM 64
#define MAX_SYS 64

typedef uint64_t Entity;
typedef uint64_t Mask;
typedef void System(int e);
typedef void GlobalSystem(void);

extern System *draw_systems[MAX_SYS];
extern System *update_systems[MAX_SYS];
extern GlobalSystem *global_systems[MAX_SYS];

extern Entity entities[MAX_ENT];

extern int entity_counter;
extern int registered_draw;
extern int registered_update;

Entity create_entity(void);
void destroy_entity(Entity e);
void reset_entities(void);

void add_component(Entity e, Mask m);
void remove_component(Entity e, Mask m);

void register_update(System *s);
void register_draw(System *s);
void register_global_system(GlobalSystem *s);
void run_update_systems(void);
void run_draw_systems(void);
void run_global_systems(void);

#define MASK_CHECK(e, mask) do { if ((entities[(e)] & (mask)) != (mask)) return; } while (0)
