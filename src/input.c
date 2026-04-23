#include <raylib.h>
#include "input.h"
#include "game.h"

void HandleInput(void)
{
    if (IsKeyPressed(KEY_ONE)) game.selectedUnitType = UNIT_ARCHER;
    if (IsKeyPressed(KEY_TWO)) game.selectedUnitType = UNIT_SWORD;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && game.hasHighlight && game.allyCount < MAX_UNITS)
    {
        game.allyUnits[game.allyCount] = (Unit){
            .position = game.highlightedCell,
            .type     = game.selectedUnitType,
        };
        game.allyCount++;
    }
}
