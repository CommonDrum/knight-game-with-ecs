#include "health.h"
#include "stdio.h"

uint64_t health_m = 0 << 1;
Health health_c[MAX_ENTITIES];

void health_system(int e)
{
    (void)e;
    printf("System");
}