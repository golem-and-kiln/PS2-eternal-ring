/* Wing-boss idle turn, action selection, strafe circle, and dash attack (0x00132E80 - 0x00133457). */
#include "common.h"
#include "entity/entity_act_f.h"

void entity_act_f_idle_turn(EntityActFCtrl *ctrl, EntityActFActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.1f) != 0) {
            entity_w44_e_set_forward_velocity(ctrl, entity_idle_turn_forward_speed);
            ctrl->step_state++;
        }
        break;
    case 1:
        if (actor->bones[0].state_id == 0x14 || actor->bones[0].state_id == 0x50) {
            entity_w44_e_set_forward_velocity(ctrl, entity_idle_turn_forward_speed);
            if (entity_ctrl_get_target_band(ctrl) != 3) {
                entity_w31_d_queue_step_handler(ctrl, entity_w42_h_select_band_action);
            }
        }
        entity_w31_d_turn_toward_target(ctrl, 50.0f);
        entity_w31_d_move_forward_xz_velocity(ctrl, wing_boss_idle_move_accel, wing_boss_idle_turn_max_speed);
        break;
    }
}

void entity_act_f_select_next(EntityActFCtrl *ctrl, EntityActFActor *actor) {
    if (ctrl->step_state == 0) {
        ctrl->state_timer = (ctrl->prev_step_fn == entity_act_f_dash_attack);
        entity_play_sfx_channel_default(ctrl, 4);
    }
    if (entity_act_f_jump_arc(ctrl, actor, &wing_boss_jump_attack_param) == 0) {
        return;
    }
    if ((ctrl->state_timer != 0) && ((rand() % 100) < 0x33)) {
        entity_w31_d_queue_step_handler(ctrl, entity_wing_jump_attack);
        return;
    }
    if (wing_boss_jump_arc_dist[0] < 100.0f) {
        entity_w31_d_queue_step_handler(ctrl, entity_act_f_dash_attack);
        return;
    }
    entity_w31_d_queue_step_handler(ctrl, entity_w42_h_select_band_action);
}

void entity_act_f_strafe_circle(EntityActFCtrl *ctrl, EntityActFActor *actor) {
    f32 yaw_diff;
    s32 prev_state;
    f32 dir;
    f32 speed;
    f32 max_speed;

    if (ctrl->step_state == 0) {
        ctrl->work_34 = 0.08f;
        ctrl->work_38 = 1.5f;
        ctrl->state_timer = -1;
        ctrl->step_state++;
        ctrl->work_30 = 0.0f;
        ctrl->sub_counter = 0;
    }
    yaw_diff = entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos);
    if (((20.0f * PI) / 180.0f) < entity_w31_d_abs_turn_toward_target(ctrl, 15.0f)) {
        entity_motion_op_b930(ctrl, 0, ctrl->step_timer, 8, 1, 0.1f);
        return;
    }
    prev_state = ctrl->state_timer;
    if (prev_state == 0xA) {
        if (yaw_diff <= DEG_TO_RAD(2.0f)) {
            dir = 1.0f;
        } else {
            dir = -1.0f;
        }
    } else {
        if (-DEG_TO_RAD(2.0f) <= yaw_diff) {
            dir = -1.0f;
        } else {
            dir = 1.0f;
        }
    }
    if (dir >= 1.0f) {
        ctrl->state_timer = 0xA;
    } else {
        ctrl->state_timer = 0xB;
    }
    speed = ctrl->work_30 + (dir * ctrl->work_34);
    max_speed = ctrl->work_38;
    ctrl->work_30 = speed;
    if (speed < -max_speed) {
        speed = -max_speed;
    } else if (max_speed < speed) {
        speed = max_speed;
    }
    ctrl->work_30 = speed;
    if (ctrl->state_timer != prev_state) {
        ctrl->sub_counter = 0;
    }
    ctrl->sub_counter++;
    entity_motion_op_b930(ctrl, ctrl->state_timer, ctrl->sub_counter, 0xA, 1, 0.1f);
    entity_actor_move_strafe(actor, ctrl->work_30, 1.0f);
    entity_w41_b_set_band_step_handler(ctrl, entity_act_f_dash_attack, entity_act_f_dash_attack, NULL, entity_act_f_idle_turn, entity_w42_h_select_band_action);
}

void entity_act_f_dash_attack(EntityActFCtrl *ctrl, EntityActFActor *actor) {
    f32 delta_y;

    if (ctrl->step_state == 0) {
        delta_y = (ctrl->target_pos[1] + 150.0f) - actor->pos[1];
        if ((delta_y > 50.0f) || (delta_y < -150.0f)) {
            entity_w31_d_queue_step_handler(ctrl, entity_wing_jump_attack);
            return;
        }
        ctrl->hit_flag = 0;
        ctrl->step_state++;
    }
    if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x14, 0, 0.08f) == 0) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if ((player_combat_flag[0] != 0) && ((rand() % 100) < 0x1F)) {
            entity_w31_d_queue_step_handler(ctrl, entity_act_f_select_next);
        }
        return;
    }
    if (ctrl->hit_flag == 0) {
        if (entity_try_apply_in_bone_state_range(ctrl, 0, 0xA, 0x23) != 0) {
            ctrl->hit_flag = 1;
        }
    }
    if (entity_motion_op_ba30(actor, 8) != 0) {
        ctrl->actor->anim_flags &= 0xFE;
        entity_w31_d_pick_step_handler(ctrl, (ctrl->hit_flag != 0) ? 0xA : 0x23, entity_wing_jump_attack, entity_w42_h_select_band_action);
    } else if (actor->bones[0].state_id == 0xA) {
        entity_play_sfx_channel_default(ctrl, 2);
    }
}
