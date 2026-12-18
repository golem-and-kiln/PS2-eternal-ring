/* Collision entity behavior callbacks and motion timer reset (0x0013D7A8 - 0x0013D834). */
#include "common.h"
#include "collision/collision_w31_f.h"
#include "collision/collision_w47_i.h"

extern s32 effect_burst_run(CollisionW31FCtrl *ctrl, void *target);
extern s32 effect_sfx_and_step_motion(CollisionW31FCtrl *ctrl, s32 anim_base, s32 part_mask);
extern void entity_act_c_step_ctrl_masked(CollisionW31FCtrl *ctrl, s32 channel_mask);

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

void collision_w31_f_step_update(CollisionW31FCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

void collision_w31_f_on_hit(CollisionW31FCtrl *ctrl) {
    if (effect_sfx_and_step_motion(ctrl, 3, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, collision_w47_i_part_idle);
    }
}

void collision_w31_f_on_damage(CollisionW31FCtrl *ctrl, CollisionW31FActor *actor) {
    effect_burst_run(ctrl, actor);
}

void collision_w31_f_reset_motion_timers(CollisionW31FCtrl *ctrl) {
    ctrl->motion_timer_b = ctrl->motion_timer_a = 0;
}
