#include "core/utils.h"


void parse_line(char* line, float* x, float* y, int* type)
{
    char c = line[0];
    int counter, i = 0;
    char word[100];
    while (c != '\0')
    {
        if (counter = 0 && c == ':')
        {
            counter++;
            i = 0;
            x = atof(word);
        }
        if (counter = 1 && c == ':')
        {
            counter++;
            i = 0;
            y = atof(word);
        }
        if (counter = 2 && c == ':')
        {
            counter++;
            i = 0;
            type = atoi(word);
        }

        word[i] = c;
        c = ++line;
        i++;
    }
}

extern void load_map(char* filename)
{
    FILE *fptr = fopen(filename, "r");

    if (fptr == NULL) {
        printf("Error: Could not open file\n");
        return;
    }
    float  x,y;

    char line[500];
    while (fgets(line, sizeof(line), fptr) != NULL) {
        printf("Read: %s", line);
    }

    fclose(fptr);
}

extern void save_map(char* filename)
{
    Mask req = MASK_POSITION | MASK_ENEMY | MASK_UNIT;
    FILE *fptr;

    fptr = fopen(filename, "w");

    for (int e = 0; e < entity_counter; e++)
    {
       if  ((entities[e] & req) == req) {
           fprintf(fptr, "%f:%f:%d\n", position_c[e].x, position_c[e].y,unit_c[e]);
       }
    }

    fclose(fptr);
}
