# ECS workflow

## Layout
```
main.c
src/
  core/        ecs, masks, game, registry
  components/  position, unit, health
  systems/     ai, render, health
  ui/          grid, input
```

Includes use the subdir prefix: `#include "core/ecs.h"`.

## Add a component
1. Add `MASK_FOO` in `src/core/masks.h`
2. Create `src/components/foo.{h,c}` with `Foo foo_c[MAX_ENT]`

## Add a system
1. Create `src/systems/foo.{h,c}` with `void foo_system(int e)`
2. First line: `MASK_CHECK(e, MASK_A | MASK_B);`
3. Register in `src/core/registry.c`:
   - `register_update(foo_system)` or `register_draw(foo_system)`

## Spawn an entity
```c
Entity e = create_entity();
add_component(e, MASK_A | MASK_B);
a_c[e] = ...;
b_c[e] = ...;
```

## Loop (main.c)
```
Input();
run_update_systems();
BeginDrawing(); BeginMode2D(camera);
  DrawGameGrid(...);
  run_draw_systems();
EndMode2D(); EndDrawing();
```
