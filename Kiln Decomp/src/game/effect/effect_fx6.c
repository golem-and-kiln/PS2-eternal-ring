/* Effect no-op callbacks and player-relative positioning (0x00162940 - 0x00162A3C). */
#include "common.h"
#include "effect/effect_fx.h"

void effect_fx_noop_a(void) {
}

void effect_fx_noop_b(void) {
}

void effect_fx_noop_c(void) {
}

void effect_fx_noop_d(void) {
}

void effect_fx_snap_behind_player(EffectFx *effect) {
    s32 pitch_idx;
    s32 yaw_idx;

    pitch_idx = (s32)((game_camera[5] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((game_camera[4] * 4096.0f) / TWO_PI) & 0xFFF;
    effect->pos[0] = game_camera[0] - ((sin_cos_table[pitch_idx] * 96.0f) * sin_cos_table[yaw_idx + 0x400]);
    effect->pos[1] = game_camera[1] - (sin_cos_table[yaw_idx] * 96.0f);
    effect->pos[2] = game_camera[2] - ((sin_cos_table[pitch_idx + 0x400] * 96.0f) * sin_cos_table[yaw_idx + 0x400]);
}
