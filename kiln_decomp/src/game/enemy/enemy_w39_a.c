/* Particle effect orbit steering and timer handlers (0x0015B638 - 0x0015B7F7). */
#include "common.h"
#include "enemy/enemy_w39_a.h"
#include <string.h>

void enemy_w39_a_activate_timer_a(EnemyW39AEffect *effect) {
    effect->active = 1;
    effect->timer = effect->duration;
}

void enemy_w39_a_steer_orbit_step(EnemyW39AEffect *effect) {
    f32 target_pos[4];
    s32 pitch_idx;
    s32 yaw_idx;

    memset(target_pos, 0, sizeof(target_pos));
    pitch_idx = (s32)((effect->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((effect->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    target_pos[3] = 1.0f;

    if (effect->mode != 0) {
        effect_aim_rot_toward(effect->pos, effect->rot, game_camera, effect->vel[1]);
    } else {
        target_pos[0] = effect_particle_extra.color[0];
        target_pos[1] = effect_particle_extra.color[1];
        target_pos[2] = effect_particle_extra.color[2];
        effect_aim_rot_toward(effect->pos, effect->rot, target_pos, effect->vel[1]);
    }

    effect->pos[0] -= effect->speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    effect->pos[1] -= effect->speed * sin_cos_table[pitch_idx];
    effect->pos[2] -= effect->speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    effect->speed += effect->vel[0];
}

void enemy_w39_a_noop_a(void) {
}

void enemy_w39_a_noop_b(void) {
}

void enemy_w39_a_activate_timer_b(EnemyW39AEffect *effect) {
    effect->active = 1;
    effect->timer = effect->duration;
}
