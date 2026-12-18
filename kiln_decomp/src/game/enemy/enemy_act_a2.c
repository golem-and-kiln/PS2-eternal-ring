/* Enemy/particle action callbacks: bounce fade init (0x0015C740 - 0x0015C813). */
#include "common.h"
#include "enemy/enemy_act_a.h"

void enemy_act_a_init_bounce_fade(EnemyActAEffect *effect) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;

    effect->timer = effect->duration;
    effect->step_count = 0;
    pitch_idx = (s32)((effect->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((effect->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    speed = effect->speed;
    effect->pitch_idx = pitch_idx;
    effect->yaw_idx = yaw_idx;
    effect->vel[0] = speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    effect->vel[1] = speed * sin_cos_table[pitch_idx];
    effect->vel[2] = speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    effect->active = 1;
}
