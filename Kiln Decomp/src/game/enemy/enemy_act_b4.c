/* Particle ember start callback (0x0015AB28 - 0x0015AB3B). */
#include "common.h"
#include "enemy/enemy_act_b.h"

void enemy_act_b_ember_start(EnemyActBEffect *effect) {
    effect->timer = 2;
    effect->sub_state = 1;
}
