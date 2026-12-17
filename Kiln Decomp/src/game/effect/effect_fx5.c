/* Floating ember effect initialization (0x00162698 - 0x0016279F). */
#include "common.h"
#include "effect/effect_fx.h"
#include <stdlib.h>

void effect_fx_float_ember_init(EffectFx *effect) {
    s32 roll;
    s32 angle_idx;

    effect->timer = 0xF0;
    roll = rand();
    effect->hold_len = 0;
    effect->flags = 0;
    effect->duration = ((roll % 8) * 8) + 0x20;
    angle_idx = (s32)(((PI - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI)) * 4096.0f) / TWO_PI) & 0xFFF;
    effect->speed = sin_cos_table[angle_idx];
    effect->vel[0] = sin_cos_table[angle_idx + 0x400];
    roll = rand();
    effect->active = 1;
    effect->vel[1] = ((f32)(roll & 0xFFFF) * (1.0f / 65536.0f)) + 1.8f;
}
