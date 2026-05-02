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
#include "systems/registry.h"
#include "prefabs/prefabs.h"
#include "core/assets.h"

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    systems_init();

    camera = (Camera2D){0};
    camera.target = (Vector2){600, 300};
    camera.offset = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    Vector2 gridPos = {screenWidth / 2 - (GRID_SIZE_X * GRID_CELL_SIZE) / 2, screenHeight - 250};
    Vector2 gridPosE = {screenWidth / 2 - (GRID_SIZE_X * GRID_CELL_SIZE) / 2, screenHeight - 750};
    gridPos = GetScreenToWorld2D(gridPos, camera);
    gridPosE = GetScreenToWorld2D(gridPosE, camera);

    spawn_grid(gridPos);
    spawn_grid(gridPosE);

    load_assets();

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        if (IsWindowResized())
        {
            camera.offset = (Vector2){GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
            screenHeight = GetScreenHeight();
            screenWidth = GetScreenWidth();
            camera.zoom = GetScreenHeight() / 1080.0f;
        }
        run_global_systems();
        run_update_systems();

        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        BeginMode2D(camera);

        run_draw_systems();

        EndMode2D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
