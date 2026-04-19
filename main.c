#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "ui.h"
#include "stdio.h"

void Input()
{

    Vector2 mouse = GetMousePosition();
    if (IsKeyPressed(KEY_A))
    {
        chosen = SWORD;
    }
    if (IsKeyPressed(KEY_S))
    {
        chosen = ARCHER;
    } if (IsKeyPressed(KEY_SPACE)) { state = !state; }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && unit_counter < 10)
    {
        units[unit_counter].pos = mouse;
        units[unit_counter].type = chosen;

        unit_counter++;
    }
}

void ai()
{
    for (int i = 0; i < 10; i++)
    {
        units[i].pos.y--;
    }
}



int main(void)
{
    Camera2D camera = {0};
    camera.target = (Vector2){600, 300};
    camera.offset = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        Input();
        if (state)
        {
            ai();
        }

        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        BeginMode2D(camera);

        DrawwGrid(screenWidth/2 - (GRID_SIZE_X*GRID_CELL_SIZE)/2,screenHeight - 250);

        DrawChosen();
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
