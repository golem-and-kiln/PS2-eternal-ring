/* Enemy/particle action callbacks: fall fade and scale pulse init (0x0015C510 - 0x0015C6FB). */
#include "common.h"
#include "enemy/enemy_act_a.h"

void enemy_act_a_init_fall_fade(EnemyActAEffect *effect) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;

    effect->timer = effect->duration;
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

void enemy_act_a_update_fall_fade(EnemyActAEffect *effect) {
    f32 vel_y;
    f32 floor_y;
    f32 next_y;
    f32 next_r;
    f32 next_g;
    f32 next_b;

    vel_y = effect->vel[1];
    floor_y = (f32)effect->fade_start;
    next_y = effect->pos[1] - vel_y;
    effect->vel[1] = vel_y + (0.294f * 3.0f);
    effect->pos[1] = next_y;
    effect->pos[0] -= effect->vel[0];
    effect->pos[2] -= effect->vel[2];
    if (next_y < floor_y) {
        effect->pos[1] = floor_y;
        effect->timer = 1;
    }
    next_r = effect->color[0] - 2.5f;
    effect->scale[0] *= 0.95f;
    effect->scale[1] *= 0.9f;
    effect->scale[2] *= 0.95f;
    if (next_r > 16.0f) {
        effect->color[0] = next_r;
    }
    next_g = effect->color[1] - 2.5f;
    if (next_g > 16.0f) {
        effect->color[1] = next_g;
    }
    next_b = effect->color[2] - 2.5f;
    if (next_b > 16.0f) {
        effect->color[2] = next_b;
    }
}

void enemy_act_a_init_scale_pulse(EnemyActAEffect *effect) {
    s32 duration;
    f32 speed;

    duration = effect->duration;
    speed = effect->speed;
    effect->active = 0;
    effect->vel[1] = speed;
    effect->timer = duration;
    effect->vel[2] = speed / (f32)(duration / 2);
}
