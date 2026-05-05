#include "core/utils.h"

extern void load_map(char[])
{

}
extern void save_map(char* filename)
{
    Mask req = MASK_POSITION | MASK_ENEMY | MASK_UNIT;
    FILE *fptr;

    fptr = fopen(filename, "w");

    for (int e = 0; e < entity_counter; e++)
    {
       if  ((entities[e] & req) == req) {
           fprintf(fptr, "%f: %f: %d\n", position_c[e].x, position_c[e].y,unit_c[e]);
       }
    }

    fclose(fptr);
}
