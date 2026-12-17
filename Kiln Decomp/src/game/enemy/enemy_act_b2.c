/* Particle spin effect initialization (0x0015A228 - 0x0015A2A3). */
#include "common.h"
#include "enemy/enemy_act_b.h"

void enemy_act_b_spin_init(EnemyActBEffect *effect) {
    s32 duration;
    f32 span;

    duration = effect->duration;
    span = (f32)(duration - effect->hold_len);
    effect->sub_state = 1;
    effect->timer = duration;
    effect->scale[1] = 0.0f;
    effect->color_step[0] = (effect->color_step[0] - effect->color[0]) / span;
    effect->color_step[1] = (effect->color_step[1] - effect->color[1]) / span;
    effect->color_step[2] = (effect->color_step[2] - effect->color[2]) / span;
}
