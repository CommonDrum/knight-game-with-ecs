#include "systems.h"
#include "core/masks.h"

void sprite_system(int e)
{
    MASK_CHECK(e, MASK_SPRITE | MASK_POSITION);
    Texture2D tex = sprite_c[e].texture;
    DrawTexture(tex, position_c[e].x - tex.width / 2, position_c[e].y - tex.height / 2, WHITE);

}
