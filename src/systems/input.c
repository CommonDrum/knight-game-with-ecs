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

        if (mask == MASK_ALLY)
        {
            switch (chosen)
            {
            case KNIGHT:
                if (crew_knights > 0) {
                    spawn_knight(highlightedField, mask);
                    crew_knights--;
                }
                break;
            case ARCHER:
                if (crew_archers > 0) {
                    spawn_archer(highlightedField, mask);
                    crew_archers--;
                }
                break;
            default: break;
            }
        }
    }
}
