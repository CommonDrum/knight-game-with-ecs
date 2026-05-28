#include "core/ecs.h"
#include <string.h>

System *draw_systems[MAX_SYS];
System *update_systems[MAX_SYS];
GlobalSystem *global_systems[MAX_SYS];

Entity entities[MAX_ENT];

int entity_counter = 0;
int registered_draw = 0;
int registered_update = 0;
int registered_global = 0;

Entity create_entity(void)
{
    if (entity_counter >= MAX_ENT) {
        printf("Exceeded entity limit\n");
        return 0;
    }
    Entity e = entity_counter++;
    entities[e] = 0;
    return e;
}

void destroy_entity(Entity e)
{
    entities[e] = 0;
}

void reset_entities(void)
{
    memset(entities, 0, sizeof(entities));
    entity_counter = 0;
}

void add_component(Entity e, Mask m)
{
    entities[e] |= m;
}

void remove_component(Entity e, Mask m)
{
    entities[e] &= ~m;
}

void register_global_system(GlobalSystem *s)
{
    if (registered_global >= MAX_SYS) {
        printf("Exceeded system limit\n");
        return;
    }
    global_systems[registered_global++] = s;
}

void register_update(System *s)
{
    if (registered_update >= MAX_SYS) {
        printf("Exceeded system limit\n");
        return;
    }
    update_systems[registered_update++] = s;
}

void register_draw(System *s)
{
    if (registered_draw >= MAX_SYS) {
        printf("Exceeded system limit\n");
        return;
    }
    draw_systems[registered_draw++] = s;
}

void run_update_systems(void)
{
    for (int e = 0; e < entity_counter; e++) {
        for (int s = 0; s < registered_update; s++) {
            update_systems[s](e);
        }
    }
}

void run_draw_systems(void)
{
    for (int e = 0; e < entity_counter; e++) {
        for (int s = 0; s < registered_draw; s++) {
            draw_systems[s](e);
        }
    }
}

void run_global_systems(void)
{
    for (int s = 0; s < registered_global; s++) {
        global_systems[s]();
    }
}
