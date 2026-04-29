#include <raylib.h>
#include "core/game.h"
#include "core/masks.h"
#include "ui/input.h"
#include "components/components.h"
#include "prefabs/prefabs.h"

void Input(void)
{
    if (IsKeyPressed(KEY_TWO))
        chosen = SWORD;
    if (IsKeyPressed(KEY_ONE))
        chosen = ARCHER;
    if (IsKeyPressed(KEY_SPACE))
    {
        switch (state)
        {
        case PAUSE:
            state = PLAY;
            break;
        case PLAY:
            state = PAUSE;
            break;
        default:
            break;
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        highlightedField.x != 0 && highlightedField.y != 0)
    {
        Mask mask = MASK_ALLY;
        if (highlightedField.y < 400) mask = MASK_ENEMY;

        switch (chosen)
        {
        case SWORD:  spawn_knight(highlightedField, mask); break;
        case ARCHER: spawn_archer(highlightedField, mask); break;
        default: break;
        }
    }
}
