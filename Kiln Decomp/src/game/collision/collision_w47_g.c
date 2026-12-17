/* Winged flyer fall collision-action step handler (0x0013B2B0 - 0x0013B36F). */
#include "common.h"
#include "collision/collision_w47_g.h"

extern void entity_act_e_deactivate(CollisionW47GCtrl *ctrl);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern s32 entity_ctrl_apply_vertical_step(CollisionW47GCtrl *ctrl, f32 delta_y);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(CollisionW47GCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_play_sfx_1c6(CollisionW47GCtrl *ctrl);
extern f32 entity_w31_d_scale_xz_velocity_and_move(CollisionW47GCtrl *ctrl, f32 scale);

void collision_w47_g_flyer_fall_step(CollisionW47GCtrl *ctrl, CollisionW47GActor *actor) {
    f32 next_vel_y;

    if (ctrl->step_state == 0) {
        ctrl->velocity[1] = 0.0f;
        ctrl->accel_y = 0.35f;
        entity_play_sfx_1c6(ctrl);
        ctrl->step_state++;
    }
    entity_w31_d_scale_xz_velocity_and_move(ctrl, 0.95f);
    entity_motion_op_b890(ctrl, 0x14, ctrl->step_timer, 0xA, 0, 0.2f);
    entity_act_h_ease_angle_toward(actor->rot, PI, 15.0f);
    next_vel_y = ctrl->velocity[1] + ctrl->accel_y;
    ctrl->velocity[1] = next_vel_y;
    if (entity_ctrl_apply_vertical_step(ctrl, next_vel_y) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}
