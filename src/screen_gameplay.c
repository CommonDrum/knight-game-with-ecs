#include <raylib.h>
#include "screen_gameplay.h"
#include "input.h"
#include "ai.h"
#include "grid.h"

void InitGameplayScreen(GameState* game)
{
    (void)game;
}

void UpdateGameplayScreen(GameState* game)
{
    HandleInput(game);
    UpdateAI(game);
}

static void DrawSelectedIcon(const GameState* game)
{
    switch (game->selectedUnitType)
    {
        case UNIT_SWORD:
            DrawRectangle(ICON_SIZE, ICON_SIZE, ICON_SIZE / 2, ICON_SIZE / 2, RED);
            break;
        case UNIT_ARCHER:
            DrawCircle(ICON_SIZE, ICON_SIZE, ICON_SIZE / 4, GREEN);
            break;
        case UNIT_NONE:
        default:
            break;
    }
}

static void DrawUnit(const Unit* unit)
{
    switch (unit->type)
    {
        case UNIT_ARCHER:
            DrawCircle((int)unit->position.x, (int)unit->position.y, ICON_SIZE / 4, GREEN);
            break;
        case UNIT_SWORD:
            DrawRectangle((int)(unit->position.x - UNIT_SIZE / 2.0f),
                          (int)(unit->position.y - UNIT_SIZE / 2.0f),
                          UNIT_SIZE, UNIT_SIZE, RED);
            break;
        case UNIT_NONE:
        default:
            break;
    }
}

static void DrawEnemies(const GameState* game)
{
    for (int i = 0; i < game->enemyCount; i++)
    {
        const Unit* enemy = &game->enemyUnits[i];
        if (enemy->type == UNIT_NONE) continue;
        DrawCircle((int)enemy->position.x, (int)enemy->position.y, 15, PURPLE);
    }
}

void DrawGameplayScreen(GameState* game)
{
    DrawGameGrid(game);

    for (int i = 0; i < game->allyCount; i++)
    {
        DrawUnit(&game->allyUnits[i]);
    }

    DrawEnemies(game);
    DrawSelectedIcon(game);
}

void UnloadGameplayScreen(GameState* game)
{
    (void)game;
}
