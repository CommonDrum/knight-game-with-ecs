#pragma once
#include "stdint.h"
#include "stdio.h"

#define MAX_ENT 10000
#define MAX_COM 64
#define MAX_SYS 64

typedef uint64_t Entity;
typedef uint64_t Mask;
typedef void System(int e);

extern System *draw_systems[MAX_SYS];
extern System *update_systems[MAX_SYS];

extern Entity entities[MAX_ENT];
Entity create_entity();
void destroy_entity();

extern int entity_counter;
extern int registered_draw;
extern int registered_update;

void add_component(Mask);
void remove_component(Mask);

void register_update(System*);
void register_draw(System*);
void run_update_systems();
void run_draw_systems();