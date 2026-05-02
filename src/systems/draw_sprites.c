#include <math.h>
#include "systems.h"
#include "core/masks.h"

#define HOP_HEIGHT      4.0f
#define HOP_RATE        14.0f   // radians/sec; PI = one full hop, so ~4.5 hops/sec
#define MOVE_EPSILON_SQ 0.01f

static Vector2 prev_pos[MAX_ENT];
static float   hop_phase[MAX_ENT];

void sprite_system(int e)
{
    MASK_CHECK(e, MASK_SPRITE | MASK_POSITION);
    Texture2D tex = sprite_c[e].texture;

    float dt = GetFrameTime();
    Vector2 cur = position_c[e];
    float dx = cur.x - prev_pos[e].x;
    float dy = cur.y - prev_pos[e].y;
    bool moving = (dx*dx + dy*dy) > MOVE_EPSILON_SQ;
    prev_pos[e] = cur;

    if (moving)
    {
        hop_phase[e] += dt * HOP_RATE;
        if (hop_phase[e] > PI) hop_phase[e] -= PI;
    }
    else
    {
        hop_phase[e] = 0.0f;
    }

    float bob_y = -sinf(hop_phase[e]) * HOP_HEIGHT;

    Vector2 pos = {
        cur.x - (tex.width * UNIT_SCALE) / 2,
        cur.y - (tex.height * UNIT_SCALE) / 2 + bob_y,
    };

    Color tint = WHITE;
    if (flash_c[e] > 0.0f)
    {
        flash_c[e] -= dt;
        float ft = flash_c[e] / 0.15f;
        if (ft < 0.0f) ft = 0.0f;
        unsigned char gb = (unsigned char)(255.0f * (1.0f - ft));
        tint = (Color){ 255, gb, gb, 255 };
    }

    DrawTextureEx(tex, pos, 0.0f, UNIT_SCALE, tint);
}
