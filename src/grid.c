#include "grid.h"

UnitType basic_setup[GRID_SIZE_Y][GRID_SIZE_X] = {
    {NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE},
    {NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE},
    {NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE},
    {NONE,NONE,NONE,NONE,ARCHER,SWORD,NONE,NONE,NONE,NONE},
    {NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE},
    {NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE,NONE},
};

void insert_units(UnitType ** template)
{
    (void)template;
    for (int c = 0; c < GRID_SIZE_Y; c++)
    {
        for (int r = 0; r < GRID_SIZE_Y; r++)
        {
            (void)enemyUnits[c];
            (void)r;
        }
    }
}
