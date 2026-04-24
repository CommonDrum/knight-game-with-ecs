#pragma once
#include "stdint.h"

#define MAX_ENT 10000
#define MAX_COM 64
#define MAX_SYS 64

typedef uint64_t Entity;
typedef uint64_t Mask;
typedef void System(Entity e);

System *draw_systems[MAX_SYS];
System *update_systems[MAX_SYS];

Entity entities[MAX_ENT];
Entity create_entity();
void destroy_entity();

int entity_counter;
int registered_draw;
int registered_update;

void add_component(Mask);
void remove_component(Mask);

void register_update(System*);
void register_draw(System*);
void run_update_systems();
void run_draw_systems();