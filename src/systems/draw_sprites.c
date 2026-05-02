#include "systems.h"
#include "core/masks.h"

void sprite_system(int e)
{
    MASK_CHECK(e, MASK_SPRITE | MASK_POSITION);
    Texture2D tex = sprite_c[e].texture;
    Vector2 pos = {
        position_c[e].x - (tex.width * UNIT_SCALE) / 2,
        position_c[e].y - (tex.height * UNIT_SCALE) / 2,
    };

    Color tint = WHITE;
    if (flash_c[e] > 0.0f)
    {
        flash_c[e] -= GetFrameTime();
        float t = flash_c[e] / 0.15f;
        if (t < 0.0f) t = 0.0f;
        unsigned char gb = (unsigned char)(255.0f * (1.0f - t));
        tint = (Color){ 255, gb, gb, 255 };
    }

    DrawTextureEx(tex, pos, 0.0f, UNIT_SCALE, tint);
}
