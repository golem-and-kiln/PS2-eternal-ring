/* Creature AI chase, strafing, hover orbit, guardian leap, and jump cycle state handlers. */
#include <math.h>
#include "common.h"
#include "map/map_creature_ai.h"

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Add(void *dst, void *lhs, void *rhs);
extern void collision_hover_charge_attack(void *ctrl, void *actor);
extern void collision_hover_update_turn_vel(void *ctrl, f32 *target_pos, f32 turn_accel, f32 max_turn_speed);
extern s32 entity_act_c_blend_channels(void *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 channel_mask);
extern s32 entity_act_d_rand_percent(void);
extern f32 entity_act_d_wrap_angle_add(f32 angle, f32 delta);
extern s32 entity_act_h_add_clamped_f32(f32 *value_ptr, f32 delta, f32 limit);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern f32 entity_act_h_rand_signed_range_f32(f32 min_val, f32 max_val);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);
extern f32 entity_ctrl_dist_xz_to_target(void *ctrl);
extern s32 entity_ctrl_get_target_band(void *ctrl);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern s32 entity_try_apply(void *slot, s32 mode);
extern s32 entity_w30_e_is_point_in_front(void *actor, f32 *point);
extern f32 entity_w31_a_calc_target_yaw_diff(void *ctrl, f32 *from_pos);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern f32 entity_w31_d_move_strafe_xz_velocity(void *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_scale_xz_velocity_and_move(void *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
// match: uses s32/void* without module-private step callback typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern void entity_w44_e_set_strafe_velocity(void *ctrl, f32 vel_x, f32 vel_z);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out_pos, void *ctrl, f32 *target_pos);
extern s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, void *ctrl, f32 *target_pos);
extern s32 hover_entity_beacon_alerted(void *ctrl);
extern void map_w30_f_attack_step(void *ctrl, void *actor);
extern void map_w47_j_hover_ease_pitch(void *ctrl, f32 target_y, f32 rate);
extern f32 map_w47_j_hover_knockback_step(void *ctrl, void *actor);
extern s32 map_w48_b_sentry_fire_shot(void *ctrl, s32 effect_id, s32 attack_idx, s32 min_cd, s32 max_cd);
extern void map_w48_b_stalker_leap_attack(void *ctrl, void *actor);
extern void map_zone_b_aim_head_bones(void *ctrl, void *actor);
extern void map_zone_b_spawn_jump_fx_a(void *ctrl, void *actor, s32 bone_state);
extern void map_zone_b_spawn_jump_fx_b(void *ctrl, void *actor, s32 bone_state);
extern void sentry_scout_set_cooldown(void *ctrl, s32 min_val, s32 max_val);

void map_stalker_chase_step(MapStalkerCtrl *ctrl, MapCreatureBody *body) {
    f32 turn_range;
    f32 target_dist;
    f32 raw_yaw;
    f32 wrapped_yaw;
    f32 yaw_diff;
    f32 rate_step;
    u16 bone_state;

    if (ctrl->step_state == 0) {
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 5, 1, 0.3f) == 0) {
            return;
        }
        turn_range = (stalker_chase_init_turn_deg * PI) / 180.0f;
        ctrl->turn_vel = entity_act_h_rand_signed_range_f32(turn_range, turn_range);
        ctrl->speed_decay = stalker_chase_coast_decay;
        ctrl->step_state += 1;
        ctrl->move_speed = 0.0f;
    }

    target_dist = Vec_DistanceXZ(body->pos, ctrl->target_pos);
    raw_yaw = entity_calc_xz_yaw(body->pos, ctrl->target_pos) + TWO_PI;
    wrapped_yaw = raw_yaw - ((f32)(s32)(raw_yaw / TWO_PI) * TWO_PI);
    yaw_diff = entity_act_h_wrap_angle_diff(wrapped_yaw - PI, body->rot[1]);

    if (ctrl->step_timer >= 0x79) {
        rate_step = stalker_chase_turn_accel_deg;
        if (yaw_diff < 0.0f) {
            rate_step = -rate_step;
        }
        map_accel_clamped_turn_rate(&ctrl->turn_vel, rate_step, stalker_chase_turn_max_deg);
    } else {
        map_decay_clamped_turn_rate(&ctrl->turn_vel, stalker_chase_turn_decay, stalker_chase_turn_min_deg);
    }

    bone_state = body->model->bones[0].state_id;
    if (bone_state == 1) {
        ctrl->move_speed = stalker_chase_lunge_speed;
        ctrl->speed_decay = stalker_chase_lunge_decay;
    } else if (bone_state == 0xC) {
        ctrl->speed_decay = stalker_chase_coast_decay;
    }

    body->rot[1] += ctrl->turn_vel;
    while (PI < body->rot[1]) {
        body->rot[1] -= TWO_PI;
    }
    while (body->rot[1] < -PI) {
        body->rot[1] += TWO_PI;
    }

    entity_w44_e_set_forward_velocity(ctrl, ctrl->move_speed);
    Vector_Add(body->pos, body->pos, ctrl->vel);
    ctrl->move_speed *= ctrl->speed_decay;

    if (ctrl->step_timer >= 0x79) {
        if ((fabsf(yaw_diff) <= DEG_TO_RAD(30.0f)) && (target_dist <= stalker_leap_trigger_dist)) {
            entity_w31_d_queue_step_handler(ctrl, map_w48_b_stalker_leap_attack);
        }
    }
}

void map_accel_clamped_turn_rate(f32 *turn_rate, f32 accel_deg, f32 max_deg) {
    f32 max_rad;
    f32 next_rate;

    max_rad = (max_deg * PI) / 180.0f;
    next_rate = *turn_rate + ((accel_deg * PI) / 180.0f);
    if (next_rate < -max_rad) {
        next_rate = -max_rad;
    } else if (max_rad < next_rate) {
        next_rate = max_rad;
    }
    *turn_rate = next_rate;
}

void map_decay_clamped_turn_rate(f32 *turn_rate, f32 decay_scale, f32 min_deg) {
    f32 min_rad;
    f32 scaled_rate;

    min_rad = (min_deg * PI) / 180.0f;
    scaled_rate = *turn_rate * decay_scale;
    if ((scaled_rate > -min_rad) && (scaled_rate < min_rad)) {
        scaled_rate = (scaled_rate < 0.0f) ? -min_rad : min_rad;
    }
    *turn_rate = scaled_rate;
}

void map_sentry_strafe_fire_step(MapSentryCtrl *ctrl, MapCreatureBody *body) {
    f32 turn_dir;
    f32 next_vel_x;
    f32 next_vel_z;

    if (ctrl->step_state == 0) {
        ctrl->action_timer = 0;
        ctrl->shot_burst_count = (entity_act_d_rand_percent() >= 0x42) ? 4 : 3;
        ctrl->step_state += 1;
    }

    ctrl->action_timer += 1;
    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x78, 1, 0.05f);

    turn_dir = (entity_w31_a_calc_target_yaw_diff(ctrl, body->pos) >= 0.0f) ? -1.0f : 1.0f;
    next_vel_x = ctrl->vel_x + (turn_dir * sentry_strafe_turn_accel);
    if (next_vel_x < -sentry_strafe_turn_max) {
        next_vel_x = -sentry_strafe_turn_max;
    } else if (sentry_strafe_turn_max < next_vel_x) {
        next_vel_x = sentry_strafe_turn_max;
    }
    ctrl->vel_x = next_vel_x;

    next_vel_z = ctrl->vel_z - sentry_strafe_speed_step;
    if (next_vel_z < -sentry_strafe_speed_max) {
        next_vel_z = -sentry_strafe_speed_max;
    } else if (sentry_strafe_speed_max < next_vel_z) {
        next_vel_z = sentry_strafe_speed_max;
    }
    ctrl->vel_z = next_vel_z;

    if (map_w48_b_sentry_fire_shot(ctrl, 0x8B, 1, 0x19, 0x28) != 0) {
        ctrl->shot_burst_count -= 1;
        if (ctrl->shot_burst_count <= 0) {
            ctrl->shot_burst_count = (entity_act_d_rand_percent() >= 0x42) ? 4 : 3;
            sentry_scout_set_cooldown(ctrl, 0x78, 0xB4);
        }
        if (ctrl->action_timer >= 0x3D) {
            entity_w41_b_set_band_step_handler(ctrl, NULL, NULL, ctrl->on_attack, ctrl->on_defend, NULL);
        }
    }
}

void map_hover_guard_orbit_step(MapHoverGuardCtrl *ctrl, MapCreatureBody *body) {
    f32 *aim_pos;
    f32 max_turn_rad;

    if (Vec_DistanceXZ(ctrl->spawn_pos, ctrl->target_pos) <= body->engage_range) {
        aim_pos = ctrl->target_pos;
    } else {
        aim_pos = ctrl->spawn_pos;
        if (hover_entity_beacon_alerted(ctrl) == 0) {
            entity_w47_d_clamp_pos_radius(NULL, ctrl, body->pos);
        }
    }

    if (aim_pos != NULL) {
        collision_hover_update_turn_vel(
            ctrl,
            aim_pos,
            (hover_turn_accel_deg * PI) / 180.0f,
            (hover_turn_max_deg * PI) / 180.0f);
    }

    body->rot[1] += ctrl->turn_vel;
    while (PI < body->rot[1]) {
        body->rot[1] -= TWO_PI;
    }
    while (body->rot[1] < -PI) {
        body->rot[1] += TWO_PI;
    }

    max_turn_rad = (hover_turn_max_deg * PI) / 180.0f;
    entity_act_h_ease_angle_toward(&ctrl->roll, (ctrl->turn_vel * -0.7853982f) / max_turn_rad, 2.0f);
    map_w47_j_hover_ease_pitch(ctrl, ctrl->spawn_pos[1] - 200.0f, 30.0f);
    map_w47_j_hover_knockback_step(ctrl, body);

    if (entity_ctrl_get_target_band(ctrl) == 1) {
        entity_w31_d_queue_step_handler(ctrl, collision_hover_charge_attack);
    }
}

void map_guardian_leap_step(MapGuardianCtrl *ctrl, MapCreatureBody *body) {
    f32 aim_yaw;

    switch (ctrl->step_state) {
    case 0:
        ctrl->active_flag = 1;
        aim_yaw = entity_calc_xz_yaw(body->pos, ctrl->target_pos) - ((guardian_leap_yaw_offset_deg * PI) / 180.0f);
        ctrl->aim_yaw = aim_yaw;
        while (PI < ctrl->aim_yaw) {
            ctrl->aim_yaw -= TWO_PI;
        }
        while (ctrl->aim_yaw < -PI) {
            ctrl->aim_yaw += TWO_PI;
        }
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        entity_act_h_ease_angle_toward(&body->rot[1], ctrl->aim_yaw, 10.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 9, ctrl->step_timer, (s16)guardian_leap_blend_frames, 0, 0.3f) != 0) {
            entity_play_sfx_channel_default(ctrl, 2);
            ctrl->vel[1] = -guardian_leap_init_vel_y;
            ctrl->gravity = guardian_leap_gravity;
            entity_calc_xz_yaw(body->pos, ctrl->target_pos);
            ctrl->hit_flag = 0;
            ctrl->step_state += 1;
            ctrl->turn_speed = guardian_leap_spin_init_speed;
            ctrl->step_timer = 0;
        }
        break;
    case 2:
        if (ctrl->step_timer == 0xE) {
            entity_play_sfx_channel_default(ctrl, 6);
        }
        if ((ctrl->hit_flag == 0) && (entity_try_apply(ctrl, 1) != 0)) {
            ctrl->hit_flag = 1;
        }
        entity_act_h_add_clamped_f32(&ctrl->turn_speed, guardian_leap_spin_accel, (guardian_leap_spin_max_deg * PI) / 180.0f);
        body->rot[1] += ctrl->turn_speed;
        while (PI < body->rot[1]) {
            body->rot[1] -= TWO_PI;
        }
        while (body->rot[1] < -PI) {
            body->rot[1] += TWO_PI;
        }
        ctrl->vel[1] += ctrl->gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->vel[1]) != 0) {
            ctrl->step_state += 1;
        }
        break;
    case 3:
        ctrl->turn_speed *= guardian_leap_spin_decay;
        body->rot[1] = entity_act_d_wrap_angle_add(body->rot[1], ctrl->turn_speed);
        if (ctrl->turn_speed <= guardian_leap_spin_stop_thresh) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 4:
        entity_act_c_blend_channels(ctrl, 3, 0xE, ctrl->step_timer, 0x14, 0, 0.3f);
        if (ctrl->step_timer >= 0x10) {
            entity_w31_d_queue_step_handler(ctrl, map_w30_f_attack_step);
        }
        break;
    }
}

void map_guardian_update_step(MapGuardianCtrl *ctrl, MapCreatureBody *body) {
    MapCreatureModel *model;

    if (ctrl->active_flag != 0) {
        map_zone_b_aim_head_bones(ctrl, body);
        body->model->aim_active = 1;
    } else {
        body->model->aim_active = 0;
    }

    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);

    if (entity_w31_d_get_step_handler(ctrl) == map_w30_f_attack_step) {
        model = body->model;
        while (PI < model->bones[2].rot[0]) {
            model->bones[2].rot[0] -= TWO_PI;
        }
        while (model->bones[2].rot[0] < -PI) {
            model->bones[2].rot[0] += TWO_PI;
        }
    }

    ctrl->target_flag = 0;
}

s32 map_zone_b_jump_cycle(MapZoneJumperCtrl *ctrl, MapCreatureBody *body) {
    s32 finished;
    s32 mode_timer;
    u16 bone_state;
    s32 next_mode;
    f32 raw_yaw;
    f32 wrapped_yaw;
    f32 target_yaw;
    f32 target_dist;
    f32 forward_speed;
    f32 strafe_speed;

    finished = 0;
    mode_timer = ctrl->mode_timer + 1;
    ctrl->mode_timer = mode_timer;
    bone_state = body->model->bones[0].state_id;
    next_mode = ctrl->mode;

    raw_yaw = entity_calc_xz_yaw(body->pos, ctrl->target_pos) + TWO_PI;
    wrapped_yaw = raw_yaw - ((f32)(s32)(raw_yaw / TWO_PI) * TWO_PI);
    target_yaw = wrapped_yaw - PI;
    target_dist = entity_ctrl_dist_xz_to_target(ctrl);

    switch (next_mode) {
    case 0:
        ctrl->vel[0] = 0.0f;
        ctrl->vel[1] = 0.0f;
        ctrl->vel[2] = 0.0f;
        ctrl->vel[3] = 0.0f;
        next_mode = 1;
        /* fallthrough */
    case 1:
        entity_act_h_ease_angle_toward(&body->rot[1], target_yaw, 10.0f);
        entity_w31_d_move_strafe_xz_velocity(ctrl, ctrl->move_speed * zone_b_jump_windup_speed_scale, 0.0f, zone_b_jump_forward_speed);
        entity_act_c_blend_or_play(ctrl, 0, (u8)ctrl->anim_a, mode_timer, 6, 0.3f, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, (u8)ctrl->anim_b, mode_timer, 6, 0.3f, 0) != 0) {
            strafe_speed = zone_b_jump_strafe_speed;
            forward_speed = ctrl->move_speed * zone_b_jump_forward_speed;
            if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, body->pos) != 0) {
                if (target_dist < ctrl->min_dist) {
                    strafe_speed = -strafe_speed;
                }
            } else if (entity_w30_e_is_point_in_front(body, ctrl->home_pos) == 0) {
                strafe_speed = -strafe_speed;
            }
            next_mode = 2;
            entity_w44_e_set_strafe_velocity(ctrl, forward_speed, strafe_speed);
            ctrl->gravity = zone_b_jump_gravity;
            ctrl->vel[1] = -zone_b_jump_init_vel_y;
        }
        break;
    case 2:
        switch (ctrl->anim_a) {
        case 10:
            map_zone_b_spawn_jump_fx_a(ctrl, body, bone_state);
            break;
        case 11:
            map_zone_b_spawn_jump_fx_b(ctrl, body, bone_state);
            break;
        }
        entity_w31_d_scale_xz_velocity_and_move(ctrl, zone_b_jump_air_drag);
        ctrl->vel[1] += ctrl->gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->vel[1]) != 0) {
            entity_play_sfx_channel_default(ctrl, 4);
            next_mode = 3;
        }
        break;
    case 3:
        entity_w31_d_scale_xz_velocity_and_move(ctrl, zone_b_jump_land_drag);
        if (entity_act_c_is_anim_finished(body, 1, ctrl->anim_b) != 0) {
            entity_play_sfx_channel_default(ctrl, 4);
            finished = 1;
        }
        break;
    }

    if (next_mode != 2) {
        entity_w31_d_turn_toward_target(ctrl, 25.0f);
    }
    ctrl->mode_timer = mode_timer;
    ctrl->mode = next_mode;
    return finished;
}
