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

    if (combat_running) return;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        highlightedField.x != 0 && highlightedField.y != 0)
    {
        switch (chosen)
        {
        case KNIGHT:
            if (crew_knights > 0) {
                spawn_knight(highlightedField, MASK_ALLY);
                crew_knights--;
            }
            break;
        case ARCHER:
            if (crew_archers > 0) {
                spawn_archer(highlightedField, MASK_ALLY);
                crew_archers--;
            }
            break;
        default: break;
        }
    }
}
