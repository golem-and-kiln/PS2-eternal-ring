/* Wyvern boss hit range, hit response, and death transition helpers. */
#include "enemy/enemy_ops.h"
#include "math/vec_math.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 effect_sfx_and_step_motion(EnemyCtrl *ctrl, s32 unused_a, s32 unused_b);
extern void enemy_w30_a_wyvern_alert(void *ctrl);
extern void enemy_w46_d_wyvern_action_takeoff(EnemyCtrl *ctrl);

s32 enemy_wyvern_check_hit_range(EnemyCtrl *ctrl, f32 *target_pos) {
    if (Vec_Distance3D(ctrl->actor->model->bones[23].mat[3], target_pos) <= enemy_wyvern_hit_range ||
        Vec_Distance3D(ctrl->actor->model->bones[24].mat[3], target_pos) <= enemy_wyvern_hit_range) {
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_recoil);
    }
    return 1;
}

s32 enemy_wyvern_on_hit(EnemyCtrl *ctrl) {
    EnemyActionFn action_fn = ctrl->action_fn;

    if (action_fn == enemy_wyvern_action_hover) {
        return 2;
    }
    if (action_fn == enemy_wyvern_action_idle || action_fn == enemy_wyvern_action_recoil) {
        enemy_wyvern_set_action(ctrl, enemy_w46_d_wyvern_action_takeoff);
    }
    return 1;
}

void enemy_wyvern_update_death(EnemyCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->track_target = 0;
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_recoil);
    }
    if (effect_sfx_and_step_motion(ctrl, 3, 0xB) != 0) {
        entity_w31_d_queue_step_handler(ctrl, enemy_w30_a_wyvern_alert);
    }
}
