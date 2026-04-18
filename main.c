#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include "stdio.h"

#define ICON_SIZE 50

        typedef enum
        {
            START,
            STOP,
        } State;

        bool state = false;

        typedef enum
        {
            SWORD,
            ARCHER,
            NONE,
        } unit;

        unit chosen = ARCHER;

        const int screenWidth = 800;
        const int screenHeight = 450;

        Vector2 units[10];
        int unit_counter = 0;

        void DrawChosen()
        {
            if (chosen == SWORD)
            {
                DrawRectangle(ICON_SIZE, ICON_SIZE, ICON_SIZE / 2, ICON_SIZE / 2, RED);
            }
            if (chosen == ARCHER)
            {
                DrawCircle(ICON_SIZE, ICON_SIZE, ICON_SIZE / 4, GREEN);
            }

            for (int i = 0; i < 10; i++)
            {
                DrawCircle(units[i].x, units[i].y, ICON_SIZE / 4, GREEN);
            }
}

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
    }
    if (IsKeyPressed(KEY_SPACE))
    {
        state = !state;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && unit_counter < 10)
    {
        units[unit_counter] = mouse;
        unit_counter++;
    }
}

void ai()
{
    for (int i = 0; i < 10; i++)
    {
        units[i].y--;
    }
}

int main(void)
{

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

        DrawCircle(screenWidth / 2 - ICON_SIZE / 2, screenHeight - ICON_SIZE / 2, ICON_SIZE / 2, GREEN);
        DrawRectangle(screenWidth / 2 + ICON_SIZE / 2, screenHeight - ICON_SIZE, ICON_SIZE, ICON_SIZE, RED);

        if (GuiButton((Rectangle){24, 24, 120, 30}, "Show Message")) state = !state;
        DrawChosen();


        EndDrawing();
    }

    CloseWindow();

    return 0;
}
