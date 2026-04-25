#include "raylib.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#pragma GCC diagnostic pop
#include "core/game.h"
#include "core/ecs.h"
#include "core/masks.h"
#include "components/components.h"
#include "core/registry.h"
#include "prefabs/prefabs.h"
#include "ui/grid.h"
#include "ui/input.h"

int main(void)
{
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    systems_init();

    camera = (Camera2D){0};
    camera.target = (Vector2){600, 300};
    camera.offset = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    Vector2 gridPos = {screenWidth / 2 - (GRID_SIZE_X * GRID_CELL_SIZE) / 2, screenHeight - 250};
    gridPos = GetScreenToWorld2D(gridPos, camera);

    spawn_archer((Vector2){500, 100}, MASK_ENEMY);

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        Input();
        run_update_systems();

        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        BeginMode2D(camera);

        DrawGameGrid(gridPos.x, gridPos.y);
        run_draw_systems();

        EndMode2D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
