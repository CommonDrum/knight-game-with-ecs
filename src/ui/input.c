#include <raylib.h>
#include "game.h"
#include "input.h"

void Input()
{

    Vector2 mouse = GetMousePosition();
    mouse = GetScreenToWorld2D(mouse ,camera);

    if (IsKeyPressed(KEY_TWO))
    {
        chosen = SWORD;
    }
    if (IsKeyPressed(KEY_ONE))
    {
        chosen = ARCHER;
    } if (IsKeyPressed(KEY_SPACE)) { state = !state; }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && unit_counter < MAX_UNIT && highlightedField.x != 0 && highlightedField.y != 0)
    {

        allayUnits[unit_counter].postion = highlightedField;
        allayUnits[unit_counter].type = chosen;

        unit_counter++;
    }
}
