/* Wyvern stub, life timer check, and action state setter. */
#include "enemy/enemy_ops.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void enemy_w37_j_wyvern_sweep_step(EnemyCtrl *ctrl, void *actor);

void enemy_wyvern_nop(void) {
}

s32 enemy_wyvern_check_dead(EnemyCtrl *ctrl) {
    if (ctrl->life_timer <= 0) {
        entity_w31_d_queue_step_handler(ctrl, enemy_w37_j_wyvern_sweep_step);
        return 1;
    }
    return 0;
}

void enemy_wyvern_set_action(EnemyCtrl *ctrl, EnemyActionFn action_fn) {
    ctrl->action_fn = action_fn;
    ctrl->phase_timer = 0;
    ctrl->phase = 0;
}
