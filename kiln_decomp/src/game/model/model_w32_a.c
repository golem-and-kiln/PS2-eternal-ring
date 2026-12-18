/* Model creature turning, head/jaw bone aiming, and target-band aim helpers (0x001397D0 - 0x00139B38). */
#include "common.h"
#include "model/model_w32_a.h"
#include <math.h>

extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ModelW32ACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_scale_velocity_and_move(ModelW32ACtrl *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(ModelW32ACtrl *ctrl, f32 turn_rate);
extern f32 entity_w31_a_calc_target_yaw_diff(ModelW32ACtrl *ctrl, f32 *from_pos);
extern f32 entity_ctrl_yaw_diff_to_target(ModelW32ACtrl *ctrl);
extern f32 entity_act_d_wrap_angle_add(f32 angle, f32 delta);
extern void entity_aim_bone_clamped_deg(ModelW32AActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, f32 *limits_deg, f32 rate);
extern s32 entity_ctrl_get_target_band(ModelW32ACtrl *ctrl);

void model_w32_a_reset_turn(ModelW32ACtrl *ctrl) {
    ctrl->turn_state = 0;
    ctrl->turn_timer = 0;
}

s32 model_w32_a_step_turn_cycle(ModelW32ACtrl *ctrl, ModelW32AActor *target) {
    s32 done = 0;
    s32 turn_state = ctrl->turn_state;
    s32 turn_timer = ctrl->turn_timer + 1;

    switch (turn_state) {
    case 0:
        ctrl->target_yaw = model_w32_a_calc_clamped_turn_yaw(ctrl, target, (model_w32_a_turn_max_deg * PI) / 180.0f);
        turn_state = 1;
        /* fall through */
    case 1:
        entity_act_h_ease_angle_toward(&target->rot[1], ctrl->target_yaw, 8.0f);
        if (entity_motion_op_b890(ctrl, 0xE, turn_timer, (s16)model_turn_cycle_blend_frames, 0, 0.3f) != 0) {
            turn_state += 1;
            turn_timer = 0;
            ctrl->velocity[0] = -cosf(HALF_PI - ctrl->target_yaw) * model_w32_a_turn_lunge_speed;
            ctrl->velocity[2] = -sinf(HALF_PI - ctrl->target_yaw) * model_w32_a_turn_lunge_speed;
        }
        break;
    case 2:
        entity_w31_d_scale_velocity_and_move(ctrl, model_turn_coast_drag);
        entity_act_h_ease_angle_toward(&target->rot[1], ctrl->target_yaw, 20.0f);
        if (turn_timer >= 0x19) {
            turn_state = 3;
        }
        break;
    case 3:
        entity_w31_d_scale_velocity_and_move(ctrl, model_turn_end_vel_decay);
        entity_w31_d_turn_toward_target(ctrl, 15.0f);
        if (turn_timer >= 0x22) {
            turn_state = 0;
            turn_timer = 0;
            done = 1;
        }
        break;
    }
    ctrl->turn_state = turn_state;
    ctrl->turn_timer = turn_timer;
    model_w32_a_play_step_sfx_on_frames(ctrl, 0x19, 0x21);
    return done;
}

f32 model_w32_a_calc_clamped_turn_yaw(ModelW32ACtrl *ctrl, ModelW32AActor *target, f32 step_rad) {
    f32 sign;
    f32 delta;

    if (entity_w31_a_calc_target_yaw_diff(ctrl, target->pos) < 0.0) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    delta = entity_act_d_wrap_angle_add(entity_ctrl_yaw_diff_to_target(ctrl), sign * step_rad);
    return entity_act_d_wrap_angle_add(
        target->rot[1],
        (delta < DEG_TO_RAD(-60.0f)) ? DEG_TO_RAD(-60.0f) : ((delta > DEG_TO_RAD(60.0f)) ? DEG_TO_RAD(60.0f) : delta));
}

void model_w32_a_aim_head(ModelW32ACtrl *ctrl, ModelW32AActor *target) {
    f32 aim_pos[4];

    aim_pos[0] = ctrl->target_pos[0];
    aim_pos[1] = ctrl->target_pos[1] + model_w32_a_aim_head_y_offset;
    aim_pos[2] = ctrl->target_pos[2];
    aim_pos[3] = 0.0f;
    entity_aim_bone_clamped_deg(target, 4, 3, aim_pos, model_w32_a_head_aim_limits_deg, model_w32_a_head_aim_rate);
}

void model_w32_a_aim_jaw(ModelW32ACtrl *ctrl, ModelW32AActor *target) {
    entity_aim_bone_clamped_deg(target, 0x10, 3, ctrl->target_pos, model_w32_a_jaw_aim_limits_deg, model_jaw_aim_rate_deg);
}

s32 model_w32_a_get_target_band_and_aim(ModelW32ACtrl *ctrl) {
    s32 band = entity_ctrl_get_target_band(ctrl);

    if (band < 4) {
        ctrl->aim_head_flag = 1;
        ctrl->aim_sub_flag = 1;
    }
    return band;
}
