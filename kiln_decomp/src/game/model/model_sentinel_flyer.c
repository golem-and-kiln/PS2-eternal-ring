/* Sentinel dash/melee combat and winged flyer orbit/swoop state machines. */
#include "common.h"
#include "core/game.h"
#include "model/model_sentinel_flyer.h"
#include <math.h>

extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern void Vector_Copy(f32 *dst, f32 *src);
extern s32 collision_w47_g_steer_from_front_peer(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *actor);
extern void collision_w41_f_flyer_hover_step(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *actor);
extern f32 entity_act_d_abs_angle_diff(f32 angle_a, f32 angle_b);
extern f32 entity_act_d_sin_quarter_turn(s32 elapsed, s32 duration);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern void entity_actor_move_forward(ModelSentinelFlyerActor *actor, f32 speed);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_ctrl_abs_target_angle(ModelSentinelFlyerCtrl *ctrl, f32 *pos);
extern s32 entity_ctrl_get_target_band(ModelSentinelFlyerCtrl *ctrl);
extern f32 entity_ctrl_yaw_diff_to_target(ModelSentinelFlyerCtrl *ctrl);
extern s32 entity_lerp_actor_yaw(ModelSentinelFlyerCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
extern s32 entity_motion_op_b540(ModelSentinelFlyerActor *actor, s32 anim_id, s32 flags);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ModelSentinelFlyerCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ModelSentinelFlyerActor *actor, s32 anim_id);
extern s32 entity_play_sfx_channel_default(ModelSentinelFlyerCtrl *ctrl, s32 channel);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_try_apply(ModelSentinelFlyerCtrl *ctrl, s32 mode);
extern s32 entity_w30_e_is_point_in_front(ModelSentinelFlyerActor *actor, f32 *point);
extern void entity_w31_a_actor_forward_offset(f32 *out_vec, ModelSentinelFlyerActor *actor, f32 offset_z);
extern s32 entity_w31_d_queue_step_handler(ModelSentinelFlyerCtrl *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(ModelSentinelFlyerCtrl *ctrl, f32 turn_rate);
// match: caller uses void* without module-private EntityW41BStepFn typedef
extern void *entity_w41_b_set_band_step_handler(ModelSentinelFlyerCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_w44_e_set_forward_velocity(ModelSentinelFlyerCtrl *ctrl, f32 speed);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out_pos, ModelSentinelFlyerCtrl *ctrl, f32 *target_pos);
extern void model_act_a_attack_step(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
extern void model_act_a_flyer_move(ModelSentinelFlyerCtrl *ctrl);
extern void model_act_a_patrol_turn(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
extern s32 model_act_a_step_turn_anim(ModelSentinelFlyerCtrl *ctrl);
extern void model_behav_sentinel_clear_beam(ModelSentinelFlyerCtrl *ctrl);
extern void model_behav_sentinel_idle(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
extern void model_behav_sentinel_on_damage(ModelSentinelFlyerCtrl *ctrl);
extern void model_behav_sentinel_on_death(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
extern void model_behav_sentinel_update(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
extern void collision_flyer_leap_attack(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
extern void model_w41_d_sentinel_start_dash(ModelSentinelFlyerCtrl *ctrl, s32 band);
extern void model_w43_e_approach_step(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
extern void model_w46_i_sentinel_beam(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target);
extern void model_w46_i_sentinel_on_alert(ModelSentinelFlyerCtrl *ctrl);
extern void script_behav_init_action_timer(ModelSentinelFlyerCtrl *ctrl);
extern s32 script_behav_is_within_anchor(ModelSentinelFlyerCtrl *ctrl);
extern void script_behav_set_anchor_range(ModelSentinelFlyerCtrl *ctrl, f32 *anchor_pos, f32 range_limit);
extern void script_behav_set_handlers_a(ModelSentinelFlyerCtrl *ctrl);

void model_sentinel_init(ModelSentinelFlyerCtrl *ctrl) {
    ctrl->push_scale = 0.6f;
    ctrl->on_update = model_behav_sentinel_update;
    ctrl->on_clear_beam = model_behav_sentinel_clear_beam;
    ctrl->on_damage_b = model_behav_sentinel_on_damage;
    ctrl->on_alert = model_w46_i_sentinel_on_alert;
    ctrl->on_death = model_behav_sentinel_on_death;
    ctrl->turn_side = 0;
    ctrl->sub_phase = 0;
    ctrl->dash_count = 0;
    ctrl->phase_work.attack_cycles = 0;
    ctrl->turn_work.raw = 0;
    ctrl->on_damage_a = model_behav_sentinel_on_damage;
    entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
}

void model_sentinel_dash_step(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target) {
    f32 target_yaw;
    f32 delta_yaw;
    f64 abs_delta;
    s32 anim_id;
    s32 band;

    switch (ctrl->step_state) {
    case 0:
        target_yaw = ctrl->motion_param.target_yaw;
        while (target_yaw > 3.1415927410125732f) {
            target_yaw -= 6.2831854820251465f;
        }
        while (target_yaw < -3.1415927410125732f) {
            target_yaw += 6.2831854820251465f;
        }
        ctrl->motion_param.target_yaw = target_yaw;
        if (entity_act_d_abs_angle_diff(target->rot[1], target_yaw) <= 0.1745329350233078f) {
            ctrl->step_state = 3;
            ctrl->step_timer = 0;
            return;
        }
        ctrl->step_param.saved_yaw = target->rot[1];
        ctrl->turn_steps = (ctrl->sub_phase != 0) ? 0x18 : 0x1E;
        delta_yaw = entity_act_h_wrap_angle_diff(ctrl->motion_param.target_yaw, target->rot[1]);
        ctrl->target_delta = delta_yaw;
        abs_delta = (f64)delta_yaw;
        if (abs_delta < 0.0) {
            abs_delta = -abs_delta;
        }
        if (abs_delta > 1.5707963705062866) {
            if (delta_yaw < -1.5707963705062866f) {
                ctrl->target_delta = -1.5707963705062866f;
            } else if (delta_yaw > 1.5707963705062866f) {
                ctrl->target_delta = 1.5707963705062866f;
            }
        }
        if (ctrl->target_delta >= 0.0f) {
            anim_id = (ctrl->turn_side != 0) ? 0xC : 0xD;
        } else {
            anim_id = (ctrl->turn_side != 0) ? 0xA : 0xB;
        }
        entity_motion_op_b540(target, anim_id, 0);
        ctrl->step_state += 1;
        ctrl->step_timer = 0;
        break;
    case 1:
        target->rot[1] = ctrl->step_param.saved_yaw;
        target->rot[1] += ctrl->target_delta * entity_act_d_sin_quarter_turn(ctrl->step_timer, ctrl->turn_steps);
        if (ctrl->step_timer < ctrl->turn_steps) {
            return;
        }
        if (target->rot[1] == ctrl->motion_param.target_yaw) {
            ctrl->wait_timer = (s16)entity_rand_range(0xA, 0x1E);
            ctrl->step_state += 1;
            return;
        }
        if (ctrl->sub_phase != 0) {
            model_w41_d_sentinel_start_dash(ctrl, ctrl->dash_count);
            return;
        }
        entity_w31_d_queue_step_handler(ctrl, model_sentinel_dash_step);
        break;
    case 2:
        ctrl->wait_timer -= 1;
        if (ctrl->wait_timer < 0) {
            ctrl->step_state += 1;
        }
        break;
    case 3:
        ctrl->step_timer = 0;
        if ((entity_w46_h_clamp_and_check_pos(NULL, ctrl, target->pos) != 0) &&
            (entity_w30_e_is_point_in_front(target, ctrl->aim_pos) == 0)) {
            ctrl->dash_count = 0;
            ctrl->step_state = 5;
            return;
        }
        ctrl->move_anim = (ctrl->turn_side != 0) ? 8 : 9;
        ctrl->turn_side = (ctrl->turn_side == 0) ? 1 : 0;
        entity_w31_a_actor_forward_offset(ctrl->push_vec, target, 50.0f);
        entity_motion_op_b540(target, ctrl->move_anim, 0);
        ctrl->step_state += 1;
        ctrl->step_timer = 0;
        break;
    case 4:
        entity_act_h_ease_angle_toward(&target->rot[1], ctrl->motion_param.target_yaw, 30.0f);
        entity_actor_move_forward(target, sinf(((f32)ctrl->step_timer * 3.1415927410125732f) / 10.0f) * 8.5f);
        if (ctrl->step_timer >= 0xA) {
            ctrl->step_state += 1;
        }
        break;
    case 5:
        ctrl->dash_count -= 1;
        band = entity_ctrl_get_target_band(ctrl);
        switch (band) {
        case 0:
            ctrl->phase_work.attack_cycles += 1;
            if ((ctrl->phase_work.attack_cycles >= 3) || (ctrl->sub_phase != 0)) {
                ctrl->phase_work.attack_cycles = 0;
                entity_w31_d_queue_step_handler(ctrl, model_sentinel_melee_attack);
                return;
            }
            break;
        case 1:
        case 2:
        case 3:
            if ((ctrl->sub_phase != 0) && (ctrl->dash_count == 0)) {
                entity_w31_d_queue_step_handler(ctrl, model_w46_i_sentinel_beam);
                return;
            }
            break;
        case 4:
            if (ctrl->sub_phase != 0) {
                model_w41_d_sentinel_start_dash(ctrl, ctrl->dash_count);
                return;
            }
            break;
        default:
            break;
        }
        if (ctrl->dash_count > 0) {
            entity_w31_d_queue_step_handler(ctrl, model_sentinel_dash_step);
        } else {
            ctrl->sub_phase = 0;
            entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
        }
        break;
    default:
        break;
    }
}

void model_sentinel_melee_attack(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target) {
    u32 hit_window;

    switch (ctrl->step_state) {
    case 0:
        entity_play_sfx_channel_default(ctrl, 1);
        ctrl->sub_phase = 1;
        ctrl->hit_flag = 0;
        ctrl->step_state += 1;
        /* fall through */
    case 1:
        if ((entity_motion_op_b890(ctrl, 0x10, ctrl->step_timer, 8, 0, 0.3f) != 0) &&
            (target->skeleton->bone0_state >= 0x14U)) {
            if (entity_ctrl_get_target_band(ctrl) == 0) {
                entity_play_sfx_channel_default(ctrl, 0);
                ctrl->step_state += 1;
            } else {
                ctrl->step_state = 3;
            }
            return;
        }
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        break;
    case 2:
        if (ctrl->hit_flag == 0) {
            hit_window = (u32)(target->skeleton->bone3_state - 0x1E);
            if ((hit_window < 0xEU) && (entity_try_apply(ctrl, 0) != 0)) {
                ctrl->hit_flag = 1;
            }
        }
        if (entity_motion_op_ba30(target, 0x10) != 0) {
            ctrl->step_state += 1;
        }
        break;
    case 3:
        ctrl->sub_phase = 0;
        ctrl->turn_side = 0;
        entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
        break;
    default:
        break;
    }
}

void model_act_a_patrol_engage(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target) {
    f32 yaw_diff;
    f64 abs_diff;

    switch (ctrl->step_state) {
    case 0:
        if (entity_w41_b_set_band_step_handler(ctrl, model_act_a_attack_step, model_w43_e_approach_step,
                                               model_w43_e_approach_step, model_w43_e_approach_step,
                                               model_act_a_patrol_turn) != 0) {
            return;
        }
        model_act_a_step_turn_anim(ctrl);
        yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
        abs_diff = (f64)yaw_diff;
        if (abs_diff < 0.0) {
            abs_diff = -abs_diff;
        }
        if (abs_diff >= 0.1745329350233078) {
            ctrl->target_delta = yaw_diff;
            ctrl->step_state += 1;
            ctrl->step_param.saved_yaw = target->rot[1];
            ctrl->step_timer = 0;
        }
        break;
    case 1:
        entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 6, 1, 0.3f);
        if (entity_lerp_actor_yaw(ctrl, ctrl->step_timer, 0x28, ctrl->step_param.saved_yaw, ctrl->target_delta) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state = 0;
        }
        break;
    default:
        break;
    }
}

void model_flyer_orbit_step(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target) {
    f32 raw_yaw;
    f32 delta_yaw;
    f32 turn_step;
    f32 max_turn;
    f32 min_turn;
    f32 next_rate;
    f32 wrapped_yaw;
    s32 band;

    if (ctrl->step_state == 0) {
        ctrl->step_state += 1;
        ctrl->turn_steps = 0;
        ctrl->motion_param.move_speed = flyer_leap_max_speed * 0.5f;
    }
    Vector_Copy(model_flyer_anchor_pos, ctrl->target_pos);
    model_flyer_anchor_pos[0] -= cosf(1.5707963705062866f - ctrl->target_rot[1]) * 500.0f;
    model_flyer_anchor_pos[1] = ctrl->aim_pos[1];
    model_flyer_anchor_pos[2] -= sinf(1.5707963705062866f - ctrl->target_rot[1]) * 500.0f;
    script_behav_set_anchor_range(ctrl, model_flyer_anchor_pos, 100.0f);
    if (collision_w47_g_steer_from_front_peer(ctrl, target) == 0) {
        if (script_behav_is_within_anchor(ctrl) == 0) {
            raw_yaw = entity_calc_xz_yaw(target->pos, ctrl->phase_work.orbit_target) + 6.2831854820251465f;
            raw_yaw -= (f32)(s32)(raw_yaw / 6.2831854820251465f) * 6.2831854820251465f;
            delta_yaw = entity_act_h_wrap_angle_diff(raw_yaw - 3.1415927410125732f, target->rot[1]);
            turn_step = (model_flyer_turn_accel_deg * 3.1415927410125732f) / 180.0f;
            if (delta_yaw >= 0.0f) {
                ctrl->turn_work.turn_rate += turn_step;
            } else {
                ctrl->turn_work.turn_rate -= turn_step;
            }
            max_turn = (model_flyer_turn_max_deg * 3.1415927410125732f) / 180.0f;
            if (ctrl->turn_work.turn_rate < -max_turn) {
                ctrl->turn_work.turn_rate = -max_turn;
            } else if (ctrl->turn_work.turn_rate > max_turn) {
                ctrl->turn_work.turn_rate = max_turn;
            }
        } else {
            min_turn = (model_flyer_turn_min_deg * 3.1415927410125732f) / 180.0f;
            next_rate = ctrl->turn_work.turn_rate * model_flyer_turn_damping;
            if ((next_rate >= min_turn) || (next_rate <= -min_turn)) {
                ctrl->turn_work.turn_rate = next_rate;
            } else if (next_rate < 0.0f) {
                ctrl->turn_work.turn_rate = -min_turn;
            } else {
                ctrl->turn_work.turn_rate = min_turn;
            }
        }
    }
    if (ctrl->aim_pos[1] < target->pos[1]) {
        entity_act_h_ease_angle_toward(&target->rot[0], -0.6981317400932312f, 50.0f);
    } else {
        entity_act_h_ease_angle_toward(&target->rot[0], 0.0f, 30.0f);
    }
    wrapped_yaw = target->rot[1] + ctrl->turn_work.turn_rate;
    while (wrapped_yaw > 3.1415927410125732f) {
        wrapped_yaw -= 6.2831854820251465f;
    }
    while (wrapped_yaw < -3.1415927410125732f) {
        wrapped_yaw += 6.2831854820251465f;
    }
    target->rot[1] = wrapped_yaw;
    model_act_a_flyer_move(ctrl);
    band = entity_ctrl_get_target_band(ctrl);
    if (band == 4) {
        ctrl->turn_steps = 0;
        return;
    }
    ctrl->turn_steps += 1;
    if ((band == 3) && (ctrl->turn_steps >= 0x3D) && (ctrl->sub_phase != 0) &&
        (entity_ctrl_abs_target_angle(ctrl, target->pos) <= 0.7853982f)) {
        entity_w31_d_queue_step_handler(ctrl, model_flyer_swoop_attack);
        return;
    }
    script_behav_init_action_timer(ctrl);
}

void model_flyer_swoop_attack(ModelSentinelFlyerCtrl *ctrl, ModelSentinelFlyerActor *target) {
    f32 next_lift;

    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    ctrl->turn_work.turn_rate = 0.0f;
    switch (ctrl->step_state) {
    case 0:
        ctrl->step_param.dive_vel_y = 0.0f;
        ctrl->step_state = 1;
        /* fall through */
    case 1:
        next_lift = ctrl->step_param.dive_vel_y + model_flyer_swoop_lift_step;
        if (next_lift > model_flyer_swoop_lift_max) {
            next_lift = model_flyer_swoop_lift_max;
        }
        ctrl->step_param.dive_vel_y = next_lift;
        if ((entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x14, 0, 0.2f) != 0) &&
            (entity_motion_op_ba30(target, 9) != 0)) {
            entity_motion_op_b540(target, 0xA, 0);
            target->pos[1] = (f32)((f64)target->pos[1] + 128.599);
            ctrl->step_state = 2;
            ctrl->step_timer = 0;
        }
        break;
    case 2:
        target->anim_flags &= 0xFE;
        next_lift = ctrl->step_param.dive_vel_y + model_flyer_swoop_lift_step;
        if (next_lift > model_flyer_swoop_lift_max) {
            next_lift = model_flyer_swoop_lift_max;
        }
        ctrl->step_param.dive_vel_y = next_lift;
        if ((ctrl->hover_height - model_flyer_swoop_drop_height) <= target->pos[1]) {
            entity_motion_op_b540(target, 0xA, 0);
            ctrl->step_state = 3;
        }
        break;
    case 3:
        next_lift = ctrl->step_param.dive_vel_y + model_flyer_swoop_lift_step;
        if (next_lift > model_flyer_swoop_lift_max) {
            next_lift = model_flyer_swoop_lift_max;
        }
        ctrl->step_param.dive_vel_y = next_lift;
        if (target->skeleton->wing_state >= 0x3DU) {
            ctrl->step_state = 4;
            ctrl->step_param.dive_vel_y = next_lift - model_flyer_swoop_rise_offset;
        }
        break;
    case 4:
        next_lift = ctrl->step_param.dive_vel_y + model_flyer_swoop_lift_step;
        if (next_lift > model_flyer_swoop_lift_max) {
            next_lift = model_flyer_swoop_lift_max;
        }
        ctrl->step_param.dive_vel_y = next_lift;
        if (ctrl->hover_height <= target->pos[1]) {
            ctrl->step_state = 5;
            ctrl->motion_param.move_speed = 0.0f;
            ctrl->step_param.dive_vel_y = 0.0f;
            ctrl->step_timer = 0;
            script_behav_set_handlers_a(ctrl);
        }
        break;
    case 5:
        if ((entity_motion_op_b890(ctrl, 0xB, ctrl->step_timer, 4, 0, 0.2f) != 0) &&
            (entity_motion_op_ba30(target, 0xB) != 0)) {
            entity_w31_d_queue_step_handler(ctrl, collision_w41_f_flyer_hover_step);
        }
        break;
    case 6:
        if (((pad_buttons_held.raw & pad_buttons_pressed) & 0x2000) != 0) {
            Vector_Copy(target->pos, ctrl->aim_pos);
            entity_w31_d_queue_step_handler(ctrl, model_flyer_orbit_step);
        }
        break;
    case 7:
        if (((pad_buttons_held.raw & pad_buttons_pressed) & 0x2000) != 0) {
            entity_w31_d_queue_step_handler(ctrl, collision_flyer_leap_attack);
        }
        break;
    default:
        break;
    }
    ctrl->motion_param.move_speed *= model_flyer_swoop_speed_decay;
    entity_w44_e_set_forward_velocity(ctrl, ctrl->motion_param.move_speed);
    Vector_Add(target->pos, target->pos, ctrl->push_vec);
    if (ctrl->step_state < 5) {
        target->pos[1] += ctrl->step_param.dive_vel_y;
    }
}
