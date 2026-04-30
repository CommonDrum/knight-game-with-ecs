#include "prefabs/prefabs.h"
#include "components/components.h"

Entity spawn_grid(Vector2 pos)
{
    Entity e = create_entity();
    add_component(e, MASK_GRID | MASK_POSITION);
    grid_c[e] = 1;
    position_c[e] = pos;
    return e;
}
