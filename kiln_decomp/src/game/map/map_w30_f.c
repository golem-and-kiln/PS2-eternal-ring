/* Map W30 F guardian patrol, turn-direction, alert dispatch, and attack handlers (0x00145258 - 0x0014575F). */
#include "common.h"
#include "map/map_w30_f.h"

extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern s32 entity_act_c_blend_channels(MapW30FCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern s32 entity_act_d_rand_percent(void);
extern s32 entity_ctrl_get_target_band(MapW30FCtrl *ctrl);
extern s32 entity_motion_op_ba30(MapW30FActor *actor, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void guardian_entity_step(MapW30FCtrl *ctrl);
extern s32 map_zone_b_dispatch_enter_a(MapW30FCtrl *ctrl);
// match: map_zone_b.h omits unused 2nd actor parameter
extern s32 map_zone_b_play_idle_motion(MapW30FCtrl *ctrl, MapW30FActor *actor);
extern void map_zone_b_set_jump_params(MapW30FCtrl *ctrl, f32 speed, f32 min_dist, s32 use_alt);

extern f32 entity_w31_a_calc_target_yaw_diff(MapW30FCtrl *ctrl, f32 *pos);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(MapW30FCtrl *ctrl, s32 channel);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, MapW30FCtrl *ctrl, f32 *pos);
extern void entity_w44_e_set_forward_velocity(MapW30FCtrl *ctrl, f32 speed);
extern f32 entity_w31_d_scale_xz_velocity_and_move(MapW30FCtrl *ctrl, f32 dist);
extern s32 entity_w31_d_queue_step_handler(MapW30FCtrl *ctrl, void *handler);
extern void map_w35_j_leap_attack(void *ctrl, void *actor);
extern s32 map_zone_b_jump_cycle(MapW30FCtrl *ctrl, MapW30FActor *actor);

void map_w30_f_idle_nop(void) {
}

void map_w30_f_patrol_step(MapW30FCtrl *ctrl, MapW30FActor *actor) {
    f32 turn_dir;
    s32 use_alt;
    s32 next_timer;

    switch (ctrl->step_state) {
    case 0:
        ctrl->active_flag = 1;
        ctrl->action_timer = 0;
        ctrl->cooldown_timer = entity_rand_range(0xA, 0x3C);
        ctrl->step_state = 1;
        /* fallthrough */
    case 1:
        turn_dir = map_w30_f_choose_turn_dir(ctrl, actor);
        use_alt = (u32)ctrl->cooldown_timer >> 31;
        if (use_alt != 0) {
            ctrl->cooldown_timer = entity_rand_range(0x78, 0x12C);
        }
        map_zone_b_set_jump_params(ctrl, turn_dir, ctrl->jump_dist, use_alt);
        ctrl->step_state = 2;
        /* fallthrough */
    case 2:
        if (map_zone_b_jump_cycle(ctrl, actor) != 0) {
            ctrl->step_timer = 0;
            ctrl->wait_timer = entity_rand_range(2, 0x1E);
            ctrl->step_state = 3;
        }
        break;
    case 3:
        map_zone_b_play_idle_motion(ctrl, actor);
        if (map_zone_b_dispatch_enter_a(ctrl) != 0) {
            return;
        }
        if (entity_ctrl_get_target_band(ctrl) == 4) {
            next_timer = ctrl->action_timer + 1;
            ctrl->action_timer = next_timer;
            if (next_timer >= 0x3D) {
                entity_w31_d_queue_step_handler(ctrl, guardian_entity_step);
                return;
            }
            break;
        }
        if (ctrl->target_flag != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_w30_f_attack_step);
            return;
        }
        ctrl->action_timer = 0;
        if (ctrl->step_timer > ctrl->wait_timer) {
            ctrl->step_state = 1;
        }
        break;
    }
    ctrl->cooldown_timer -= 1;
}

f32 map_w30_f_choose_turn_dir(MapW30FCtrl *ctrl, MapW30FActor *actor) {
    f32 delta[4];
    f32 base_dir;

    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
        Vector_Subtract(delta, ctrl->home_pos, actor->pos);
        return (((delta[0] * actor->forward[0]) + (delta[2] * actor->forward[2])) >= 0.0f) ? -1.0f : 1.0f;
    }
    base_dir = -1.0f;
    if (entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos) < 0.0) {
        base_dir = 1.0f;
    }
    return (entity_act_d_rand_percent() < 0x1F) ? base_dir : -base_dir;
}

void map_w30_f_alert_dispatch(MapW30FCtrl *ctrl) {
    if (entity_ctrl_get_target_band(ctrl) == 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w35_j_leap_attack);
        return;
    }
    entity_w31_d_queue_step_handler(ctrl, map_w35_j_leap_attack);
}

void map_w30_f_attack_step(MapW30FCtrl *ctrl, MapW30FActor *actor) {
    u16 bone_state;

    switch (ctrl->step_state) {
    case 0:
        ctrl->active_flag = 0;
        ctrl->action_timer = entity_rand_range(2, 4);
        ctrl->step_state = 1;
        /* fallthrough */
    case 1:
        entity_play_sfx_channel_default(ctrl, 3);
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_timer = 0;
        ctrl->move_accel = map_w30_f_attack_move_accel;
        ctrl->step_state = 2;
        ctrl->move_flag = 1;
        map_zone_b_play_idle_motion(ctrl, actor);
        /* fallthrough */
    case 2:
        if (entity_act_c_blend_channels(ctrl, 3, 0xF, ctrl->step_timer, 4, 0, 0.3f) != 0) {
            bone_state = actor->model->bones[0].state_id;
            if (bone_state == 0) {
                entity_w44_e_set_forward_velocity(ctrl, -map_zone_b_attack_backstep_speed);
            }
            if (bone_state == 0x19) {
                entity_play_sfx_channel_default(ctrl, 4);
                entity_w44_e_set_forward_velocity(ctrl, -map_w30_f_attack_recoil_speed);
                ctrl->move_accel = map_zone_b_attack_move_accel;
            }
            if (entity_motion_op_ba30(actor, 0xF) != 0) {
                entity_play_sfx_channel_default(ctrl, 4);
                ctrl->action_timer -= 1;
                ctrl->move_accel = map_w30_f_attack_recoil_accel;
                ctrl->wait_timer = 0xA;
                ctrl->active_flag = 1;
                ctrl->step_state = 3;
                ctrl->step_timer = 0;
                ctrl->move_flag = 0;
            }
        }
        break;
    case 3:
        if ((ctrl->target_flag != 0) && (ctrl->action_timer != 0)) {
            ctrl->step_state = 1;
            ctrl->step_timer = 0;
        } else if (ctrl->step_timer > ctrl->wait_timer) {
            map_zone_b_play_idle_motion(ctrl, actor);
            entity_w31_d_queue_step_handler(ctrl, map_w30_f_patrol_step);
        }
        break;
    }
    entity_w31_d_scale_xz_velocity_and_move(ctrl, ctrl->move_accel);
}
