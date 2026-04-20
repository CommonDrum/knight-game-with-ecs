#include <raylib.h>
#include "settings.h"

void Input()
{

    Vector2 mouse = GetMousePosition();
    mouse = GetScreenToWorld2D(mouse ,camera);
    
    if (IsKeyPressed(KEY_A))
    {
        chosen = SWORD;
    }
    if (IsKeyPressed(KEY_S))
    {
        chosen = ARCHER;
    } if (IsKeyPressed(KEY_SPACE)) { state = !state; }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && unit_counter < 10 && highlightedField.x != 0 && highlightedField.y != 0)
    {

        units[unit_counter].pos = highlightedField;
        units[unit_counter].type = chosen;

        unit_counter++;
    }
}