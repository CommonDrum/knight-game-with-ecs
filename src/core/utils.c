#include "core/utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "components/components.h"
#include "prefabs/prefabs.h"
#include "core/ecs.h"
#include "core/masks.h"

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

const char* difficulty_prefix(Difficulty d)
{
    switch (d) {
        case DIFF_EASY: return "easy";
        case DIFF_MID:  return "mid";
        case DIFF_HARD: return "hard";
        default:        return "easy";
    }
}

void shuffle_map_pool(void)
{
    for (int i = 0; i < MAPS_PER_DIFFICULTY; i++) {
        map_pool[i] = i + 1;
    }
    for (int i = MAPS_PER_DIFFICULTY - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = map_pool[i];
        map_pool[i] = map_pool[j];
        map_pool[j] = tmp;
    }
    map_pool_cursor = 0;
}

void load_next_battle_map(void)
{
    if (map_pool_cursor >= MAPS_PER_DIFFICULTY) {
        map_pool_cursor = 0;
    }
    char name[64];
    snprintf(name, sizeof(name), "%s_%d.txt",
             difficulty_prefix(current_difficulty),
             map_pool[map_pool_cursor++]);
    load_map(name);
}

void collect_survivors_into_crew(void)
{
    Mask req = MASK_ALLY | MASK_UNIT | MASK_HEALTH;
    for (int e = 0; e < entity_counter; e++) {
        if ((entities[e] & req) == req && health_c[e] > 0) {
            switch (unit_c[e]) {
                case KNIGHT: crew_knights++; break;
                case ARCHER: crew_archers++; break;
                default: break;
            }
        }
    }
}

void start_battle(void)
{
    reset_entities();

    float grid_w = GRID_SIZE_X * GRID_CELL_SIZE;
    float grid_h = GRID_SIZE_Y * GRID_CELL_SIZE;
    float grid_gap = 80.0f;

    Vector2 gridPos  = { camera.target.x - grid_w / 2, camera.target.y + grid_gap / 2 };
    Vector2 gridPosE = { camera.target.x - grid_w / 2, camera.target.y - grid_gap / 2 - grid_h };

    spawn_grid(gridPos);
    spawn_grid(gridPosE);

    load_next_battle_map();
    battle_active = true;
}
