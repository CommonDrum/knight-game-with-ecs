#include "ecs.h"

entity_counter = 0;
registered_draw = 0;
registered_update = 0;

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