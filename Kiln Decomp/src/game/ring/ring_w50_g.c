/* Ring spell orbital positioning helper (0x001A6BA0 - 0x001A6D2F). */
#include "common.h"
#include "ring/ring_w50_g.h"

void ring_w50_g_update_orbit_pos(RingW50GSpell *spell, s32 step) {
    f32 radius;
    f32 scale_idx;
    s32 yaw_idx;
    s32 pitch_idx;

    Vector_Copy(spell->rot, game_camera_rot);
    if (step >= 0x1E) {
        radius = ((f32)(0x3C - step) * 96.0f) / 30.0f;
    } else {
        radius = 96.0f;
    }
    scale_idx = 4096.0f;
    yaw_idx = (s32)((spell->rot[1] * scale_idx) / TWO_PI) & 0xFFF;
    pitch_idx = (s32)((spell->rot[0] * scale_idx) / TWO_PI) & 0xFFF;
    spell->pos[0] = (-radius * sin_cos_table[yaw_idx]) * sin_cos_table[pitch_idx + 0x400];
    spell->pos[1] = -radius * sin_cos_table[pitch_idx];
    spell->pos[2] = (-radius * sin_cos_table[yaw_idx + 0x400]) * sin_cos_table[pitch_idx + 0x400];
    Vector_Add(spell->pos, spell->pos, game_camera);
    spell->rot[1] += ((f32)(0x3C - step) * PI) / 60.0f;
    spell->rot[0] = -spell->rot[0];
}
