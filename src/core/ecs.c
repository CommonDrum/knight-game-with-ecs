#include "ecs.h"

System *draw_systems[MAX_SYS];
System *update_systems[MAX_SYS];

Entity entities[MAX_ENT];

int entity_counter = 0;
int registered_draw = 0;
int registered_update = 0;

Entity create_entity(){
    return entity_counter++;
}

void register_update(System *system)
{
    if (registered_update >= MAX_SYS)
        {
            printf("Exceeded system limit");
            return;
        }
    update_systems[registered_update++] = system; 
}

void run_draw_systems()
{
    for (int e = 0; e < entity_counter; e++)
    {
        for (int s = 0; s < registered_draw; s++)
        {
            draw_systems[s](e);
        }
    }
}

void run_update_systems()
{
    for (int e = 0; e < entity_counter; e++)
    {
        for (int s = 0; s < registered_update; s++)
        {
            update_systems[s](e);
        }
    }
}