/* Enemy leap behaviors (0x00147708 - 0x00147A27). */
#include "common.h"
#include "enemy/enemy_behav.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b540(void *ctrl, s32 anim_id, s32 flags);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);

extern s32 entity_try_apply_in_bone_state_range(void *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 param);
extern f32 entity_w31_d_scale_xz_velocity_and_move(void *ctrl, f32 dist);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 map_w39_g_idle_step(EnemyBehavCtrl *ctrl, void *actor);

void enemy_leap_slam(EnemyBehavCtrl *ctrl) {
    ctrl->flags |= 8;
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 4.0f);
        entity_w44_e_set_forward_velocity(ctrl, -enemy_leap_slam_forward_speed);
        ctrl->step_timer = 0;
        ctrl->step_state += 1;
        ctrl->velocity[1] = -enemy_leap_slam_init_vel_y;
        /* fallthrough */
    case 1:
        entity_motion_op_b890(ctrl, 0x11, ctrl->step_timer, 6, 0, 0.3f);
        entity_w31_d_scale_xz_velocity_and_move(ctrl, map_enemy_xz_vel_decay);
        ctrl->velocity[1] += enemy_leap_gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (entity_motion_op_b890(ctrl, 0x12, ctrl->step_timer, 0x1E, 0, 0.2f) != 0) {
            ctrl->flags &= ~8;
            entity_w31_d_queue_step_handler(ctrl, map_w39_g_idle_step);
        }
        break;
    }
}

void enemy_leap_pursue(EnemyBehavCtrl *ctrl, EnemyBehavActor *target) {
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 8.0f);
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0xA, 0, 0.1f) != 0) {
            ctrl->action_timer = 8;
            ctrl->step_state += 1;
            ctrl->anim_sub = 0;
        }
        break;
    case 1:
        if (ctrl->anim_sub == 0) {
            if (entity_try_apply_in_bone_state_range(ctrl, 0, 8, 0x270F) != 0) {
                ctrl->anim_sub = 1;
            }
        }
        if (entity_motion_op_ba30(target, 8) != 0) {
            if (--ctrl->action_timer < 0) {
                ctrl->step_state += 1;
            }
        }
        break;
    case 2:
        if (entity_ctrl_get_target_band(ctrl) != 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_leap_slam);
            return;
        }
        entity_motion_op_b540(target, 9, 0);
        ctrl->action_timer = 8;
        ctrl->step_state += 1;
        ctrl->anim_sub = 0;
        /* fallthrough */
    case 3:
        if (ctrl->anim_sub == 0) {
            if (entity_try_apply_in_bone_state_range(ctrl, 1, 8, 0x270F) != 0) {
                ctrl->anim_sub = 1;
            }
        }
        if (entity_motion_op_ba30(target, 9) != 0) {
            if (--ctrl->action_timer < 0) {
                entity_w31_d_queue_step_handler(ctrl, enemy_leap_slam);
            }
        }
        break;
    }
}
