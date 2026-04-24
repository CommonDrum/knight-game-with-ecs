#include <raylib.h>
#include "core/game.h"
#include "ui/input.h"
#include "components/unit.h"

void Input(void)
{
    if (IsKeyPressed(KEY_TWO))   chosen = SWORD;
    if (IsKeyPressed(KEY_ONE))   chosen = ARCHER;
    if (IsKeyPressed(KEY_SPACE)) state = !state;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        highlightedField.x != 0 && highlightedField.y != 0)
    {
        spawn_ally(highlightedField, chosen);
    }
}
