#include <raylib.h>
#include "core/game.h"
#include "core/masks.h"
#include "components/components.h"
#include "prefabs/prefabs.h"
#include "core/utils.h"

void input_system(void)
{
    if (IsKeyPressed(KEY_E))
    {
        save_map("example.txt");
    }
    if (IsKeyPressed(KEY_L))
    {
        load_map("example.txt");
    }
    if (IsKeyPressed(KEY_TWO))
        chosen = KNIGHT;
    if (IsKeyPressed(KEY_ONE))
        chosen = ARCHER;
    if (IsKeyPressed(KEY_SPACE))
    {
        switch (state_manager.pause)
        {
        case PAUSE:
            state_manager.pause= PLAY;
            break;
        case PLAY:
            state_manager.pause= PAUSE;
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
        case KNIGHT:  spawn_knight(highlightedField, mask); break;
        case ARCHER: spawn_archer(highlightedField, mask); break;
        default: break;
        }
    }
}
