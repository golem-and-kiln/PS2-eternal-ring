/* Spell directional offset and camera-relative placement helpers (0x0017CF10 - 0x0017D0B7). */
#include "common.h"
#include "effect/effect_w45_a.h"
#include <stdlib.h>

void effect_w45_a_offset_pos_by_rot(EffectW45ASpell *spell, f32 distance) {
    s32 yaw_idx;
    s32 pitch_idx;

    if (((spell->flags & 0x300) >> 8) == 1) {
        yaw_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
        pitch_idx = (s32)((spell->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
        spell->pos[0] -= (distance * sin_cos_table[yaw_idx]) * sin_cos_table[pitch_idx + 0x400];
        spell->pos[1] -= distance * sin_cos_table[pitch_idx];
        spell->pos[2] -= (distance * sin_cos_table[yaw_idx + 0x400]) * sin_cos_table[pitch_idx + 0x400];
    }
}

void effect_w45_a_place_behind_camera(EffectW45ASpell *spell, f32 distance) {
    s32 angle_idx = 0;

    rand();
    angle_idx = (s32)(((f32)angle_idx * 4096.0f) / TWO_PI) & 0xFFF;
    spell->pos[0] = game_camera.pos[0] - (distance * sin_cos_table[angle_idx]);
    spell->pos[1] = player_eye_height_offset[0];
    spell->pos[2] = game_camera.pos[2] - (distance * sin_cos_table[angle_idx + 0x400]);
}
