#include "game.h"

void InitGame(GameState* game)
{
    *game = (GameState){0};

    game->currentScreen    = SCREEN_GAMEPLAY;
    game->selectedUnitType = UNIT_ARCHER;

    game->camera.target   = (Vector2){600, 300};
    game->camera.offset   = (Vector2){SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
    game->camera.rotation = 0.0f;
    game->camera.zoom     = 1.0f;

    Vector2 gridScreen = {
        SCREEN_WIDTH / 2.0f - (GRID_SIZE_X * GRID_CELL_SIZE) / 2.0f,
        SCREEN_HEIGHT - 250,
    };
    game->gridOrigin = GetScreenToWorld2D(gridScreen, game->camera);

    game->enemyUnits[0] = (Unit){.position = (Vector2){500, 100}, .type = UNIT_ARCHER};
    game->enemyCount    = 1;
}

void ShutdownGame(GameState* game)
{
    (void)game;
}
