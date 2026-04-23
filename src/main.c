#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include "game.h"
#include "input.h"
#include "ai.h"
#include "grid.h"
#include "render.h"

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "mech-blade");
    SetTargetFPS(60);

    InitGame();

    while (!WindowShouldClose())
    {
        HandleInput();
        UpdateAI();

        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        BeginMode2D(game.camera);

        DrawGameGrid();
        DrawUnits();

        EndMode2D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
