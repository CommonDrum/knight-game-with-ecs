#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "game.h"
#include "render.h"
#include "ui.h"
#include "stdio.h"
#include "ai.h"
#include "input.h"

int main(void)
{
    Unit enemy = {(Vector2){500,100}, ARCHER};
    enemyUnits[0] = enemy;

    camera = (Camera2D){0};
    camera.target = (Vector2){600, 300};
    camera.offset = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    Vector2 gridPos = {screenWidth/2 - (GRID_SIZE_X*GRID_CELL_SIZE)/2,screenHeight - 250};
    gridPos = GetScreenToWorld2D(gridPos,camera);

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        Input();
        if (true)
        {
            ai();
        }

        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        BeginMode2D(camera);

        DrawGameGrid(gridPos.x, gridPos.y);

        DrawChosen();
        draw_enemies();
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
