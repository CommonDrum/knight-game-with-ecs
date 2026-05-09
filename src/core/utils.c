#include "core/utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "components/components.h"
#include "prefabs/prefabs.h"

void parse_line(char* line, float* x, float* y, int* unit)
{

    char* swap = line;
    char buffer[100];
    int counter = 0;

    while (*line != '\0')
    {
        if (*line == ':')
        {
            *line = '\0';
            strcpy(buffer, swap);

            if (counter == 0) *x = atof(buffer);
            if (counter == 1) *y = atof(buffer);
            if (counter == 2) *unit = atoi(buffer);


            counter++;
            line++;
            swap = line;
            continue;
        }

        line++;
    }

}

void add_entity(float x, float y, UnitType unit)
{
    Entity e = 0;
    switch (unit)
    {
        case ARCHER: e = spawn_archer((Vector2){x, y}, MASK_ENEMY); break;
        case KNIGHT: e = spawn_knight((Vector2){x, y}, MASK_ENEMY); break;
        default: break;
    }
}

extern void load_map(char* filename)
{
    FILE *fptr = fopen(filename, "r");
    float x,y;
    int unit;

    if (fptr == NULL) {
        printf("Error: Could not open file\n");
        return;
    }
    float  x,y;

    char line[500];
    while (fgets(line, sizeof(line), fptr) != NULL) {
        parse_line(line, &x, &y, &unit);
        add_entity(x, y, unit);
        printf("%f:%f:%d:\n", x, y, unit);
    }

    fclose(fptr);
}

extern void save_map(char* filename)
{
    Mask req = MASK_POSITION | MASK_ENEMY | MASK_UNIT;
    FILE *fptr;

    fptr = fopen(filename, "w");

    if (fptr == NULL) {
        printf("Error: Could not open file for writing\n");
        return;
    }

    for (int e = 0; e < entity_counter; e++)
    {
       if  ((entities[e] & req) == req) {
           fprintf(fptr, "%f:%f:%d:\n", position_c[e].x, position_c[e].y,unit_c[e]);
       }
    }

    fclose(fptr);
}
