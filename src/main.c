#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include "game.h"
#include "screen_gameplay.h"

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "mech-blade");
    SetTargetFPS(60);

    GameState game;
    InitGame(&game);
    InitGameplayScreen(&game);

    while (!WindowShouldClose())
    {
        switch (game.currentScreen)
        {
            case SCREEN_GAMEPLAY: UpdateGameplayScreen(&game); break;
        }

        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        BeginMode2D(game.camera);

        switch (game.currentScreen)
        {
            case SCREEN_GAMEPLAY: DrawGameplayScreen(&game); break;
        }

        EndMode2D();
        EndDrawing();
    }

    UnloadGameplayScreen(&game);
    ShutdownGame(&game);
    CloseWindow();

    return 0;
}
