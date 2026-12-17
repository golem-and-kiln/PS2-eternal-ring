/* Particle part-tracking initialization (0x0015A0F8 - 0x0015A147). */
#include "common.h"
#include "enemy/enemy_act_b.h"

void enemy_act_b_part_track_init(EnemyActBEffect *effect) {
    s32 part_idx;

    effect->timer = effect->duration;
    effect->sub_state = 1;
    item_reset_invalid_part_states(effect->model);
    part_idx = item_w44_c_find_active_part(effect->model);
    effect->variant = part_idx;
    if (part_idx == 0x270F) {
        effect->active_id = 0;
    }
}
