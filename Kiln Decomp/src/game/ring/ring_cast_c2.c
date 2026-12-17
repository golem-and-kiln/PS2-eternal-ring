/* Ring cast front-position calculation helper (0x001A5360 - 0x001A53E4). */
#include "common.h"
#include "ring/ring_cast_c.h"

void ring_cast_c_calc_front_pos(RingCastCSpell *spell, f32 *out_pos) {
    s32 angle_idx;

    angle_idx = (s32)(spell->rot[1] * 4096.0f / TWO_PI) & 0xFFF;
    out_pos[0] = spell->pos[0] - sin_cos_table[angle_idx] * 640.0f;
    out_pos[1] = spell->pos[1];
    out_pos[2] = spell->pos[2] - sin_cos_table[angle_idx + 0x400] * 640.0f;
}
