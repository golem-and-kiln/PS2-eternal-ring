/* Player/unit flyer behavior: hit reaction and death fall callbacks. */
#include "common.h"
#include "player/player_behav.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);

extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void entity_act_e_deactivate(void *ctrl);
extern void collision_w46_c_flyer_chase(PlayerBehavCtrl *ctrl, PlayerBehavActor *target);

void player_flyer_on_hit(PlayerBehavCtrl *ctrl) {
    ctrl->sub_phase = 0;
    ctrl->velocity[1] += 0.03f;
    effect_push_step_primary(ctrl, 3);
    if (ctrl->step_timer >= 0x15) {
        entity_w31_d_queue_step_handler(ctrl, collision_w46_c_flyer_chase);
    }
}

void player_flyer_on_die(PlayerBehavCtrl *ctrl) {
    f32 next_vel_y;

    if (ctrl->step_state == 0) {
        ctrl->sub_phase = 0;
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_state += 1;
    }
    entity_motion_op_b890(ctrl, 2, ctrl->step_timer, 0xA, 0, 0.1f);
    next_vel_y = ctrl->velocity[1] + 0.3f;
    ctrl->velocity[1] = next_vel_y;
    if (entity_ctrl_apply_vertical_step(ctrl, next_vel_y) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}
