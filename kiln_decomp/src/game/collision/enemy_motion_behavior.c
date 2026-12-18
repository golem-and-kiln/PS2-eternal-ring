/* Winged flyer leap/hover patrol, boss lunge/death sequences, and circular orbit pose updates. */
#include "common.h"
#include "collision/enemy_motion_behavior.h"
#include <math.h>

extern void Vector_Add(void *dst, void *lhs, void *rhs);
extern void collision_act_a_free_voice(void *ctrl);
extern void collision_act_a_sync_spawn_pos(void *ctrl);
extern void collision_act_a_wing_flap_update(void *ctrl, void *actor);
extern void collision_w29_d_boss_patrol(void *ctrl);
extern s32 collision_w31_f_is_channel_anim_finished(void *ctrl);
extern void collision_w31_f_set_sub_mode(void *ctrl, s32 sub_mode);
extern void collision_w31_f_set_track_flag(void *ctrl, s32 track_flag);
extern s32 collision_w36_b_should_engage_target(void *ctrl);
extern s32 collision_w42_d_play_channel_anim_a(void *ctrl);
extern s32 collision_w42_d_play_channel_anim_b(void *ctrl);
extern void collision_w47_h_fall_and_deactivate(void *ctrl, void *actor);
extern void effect_set_origin(void *ctrl, f32 *vec);
extern s32 entity_act_c_try_play_anim(void *ctrl, s32 channel, s32 anim_id, s32 loop, f32 blend_speed);
extern f32 entity_act_d_sin_quarter_turn(s32 step, s32 total);
extern void entity_act_e_deactivate(void *ctrl);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern void entity_actor_world_to_local_delta(f32 *out_delta, void *actor, f32 *local_delta);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern s32 entity_motion_op_b540(void *slot, s32 anim_id, s32 flags);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(void *slot, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *slot, s32 anim_id);
extern s32 entity_play_sfx_1c6(void *slot);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_rand_range_f32(f32 min_val, f32 max_val);
extern void entity_turn_toward_pos(void *ctrl, f32 *target_pos, f32 turn_rate);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern f32 entity_w31_d_move_forward_xz_velocity(void *ctrl, f32 speed, f32 max_speed);
extern f32 entity_w31_d_move_local_velocity(void *ctrl, f32 *local_delta, f32 max_speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern CollisionFlyerCtrl *entity_w49_c_find_nearest_peer(void *ctrl, f32 max_dist);
extern s32 map_zone_c_is_parent_dead(void *ctrl);
extern void ring_update_prompt_param(s32 slot_idx, s32 item_id, f32 scale);
extern void script_behav_set_handlers_b(void *ctrl);

extern void entity_world_to_actor_local_neg_xz(f32 *out_delta, void *actor, f32 *world_pos);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern void model_flyer_orbit_step(void *ctrl, void *actor);
extern void collision_flyer_chase_step(void *ctrl, void *actor);

void collision_flyer_leap_attack(CollisionFlyerCtrl *ctrl, CollisionMotionActor *actor) {
    ctrl->dash_flag = 0;
    switch (ctrl->step_state) {
    case 0:
        if ((entity_motion_op_b890(ctrl, 0xE, ctrl->step_timer, 0xA, 0, 0.2f) != 0) &&
            (actor->model->bones[0].state_id >= 0x54U)) {
            entity_motion_op_b540(actor, 0xF, 0);
            ctrl->step_state = 1;
            ctrl->step_timer = 0;
            actor->pos[1] += -124.319f;
            ctrl->jump_vel_y = -flyer_leap_init_vel_y;
            script_behav_set_handlers_b(ctrl);
        }
        break;
    case 1:
        actor->anim_flags &= 0xFEU;
        if ((s32)flyer_leap_hang_ticks < ctrl->step_timer) {
            actor->anim_flags |= 1U;
            ctrl->step_state++;
        }
        break;
    case 2:
        if (entity_motion_op_ba30(actor, 0xF) != 0) {
            entity_w31_d_queue_step_handler(ctrl, model_flyer_orbit_step);
        }
        break;
    }

    if (ctrl->step_state > 0) {
        ctrl->move_speed += flyer_leap_accel;
        if (flyer_leap_max_speed < ctrl->move_speed) {
            ctrl->move_speed = flyer_leap_max_speed;
        }
        entity_w44_e_set_forward_velocity(ctrl, ctrl->move_speed);
        Vector_Add(actor->pos, actor->pos, ctrl->velocity);
        actor->pos[1] += ctrl->jump_vel_y;
        ctrl->jump_vel_y += flyer_leap_gravity;
    }
}

void collision_boss_death_sequence(CollisionBossMotionCtrl *ctrl, CollisionMotionActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        collision_w31_f_set_track_flag(ctrl, 0);
        if (ctrl->sub_mode == 0) {
            ctrl->wait_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 1:
        ctrl->wait_timer++;
        if ((ctrl->wait_timer >= 0x29) && (entity_act_c_try_play_anim(ctrl, 0, 2, 0, 0.1f) != 0)) {
            entity_play_sfx_1c6(ctrl);
            ctrl->wait_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 2:
        if (entity_motion_op_ba30(actor, 2) != 0) {
            ctrl->wait_timer++;
            if (ctrl->wait_timer >= 0x3D) {
                entity_act_e_deactivate(ctrl);
            }
        }
        break;
    }

    if (ctrl->step_state != 2) {
        if (entity_act_c_try_play_anim(ctrl, 0, 2, 0, 0.1f) != 0) {
            actor->anim_flags &= 0xFEU;
        }
    }
}

void collision_boss_dash_step(CollisionBossMotionCtrl *ctrl) {
    switch (ctrl->motion_state) {
    case 0:
        collision_w42_d_play_channel_anim_b(ctrl);
        entity_w44_e_set_forward_velocity(ctrl, boss_dash_init_speed);
        ctrl->motion_timer = 0;
        ctrl->motion_state++;
        break;
    case 1:
        if (ctrl->motion_timer == 0x2E) {
            entity_play_sfx_channel_default(ctrl, 2);
        }
        if (ctrl->motion_timer < 0x2F) {
            entity_w31_d_move_forward_xz_velocity(ctrl, boss_dash_accel, boss_dash_max_speed);
        }
        if (collision_w31_f_is_channel_anim_finished(ctrl) != 0) {
            ctrl->motion_state++;
        }
        break;
    case 2:
        if (ctrl->track_flag != 0) {
            collision_w31_f_set_sub_mode(ctrl, ctrl->track_flag);
        }
        break;
    }
}

void collision_boss_lunge_step(CollisionBossMotionCtrl *ctrl, CollisionMotionActor *actor) {
    s32 target_band;
    f32 raw_yaw;
    f32 wrapped_yaw;
    f32 yaw_diff;
    f32 abs_diff;
    f32 max_turn;
    f32 turn_frac;

    switch (ctrl->motion_state) {
    case 0:
        if (ctrl->track_flag != 2) {
            collision_w31_f_set_sub_mode(ctrl, ctrl->track_flag);
            return;
        }
        target_band = entity_ctrl_get_target_band(ctrl);
        if (target_band == 0) {
            return;
        }
        if ((target_band == 4) && (entity_w31_d_get_step_handler(ctrl) != collision_w29_d_boss_patrol)) {
            return;
        }
        raw_yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + 6.2831854820251465f;
        wrapped_yaw = raw_yaw - ((f32)(s32)(raw_yaw / 6.2831854820251465f) * 6.2831854820251465f);
        yaw_diff = entity_act_h_wrap_angle_diff(wrapped_yaw - 3.1415927410125732f, actor->rot[1]);
        abs_diff = fabsf(yaw_diff);
        if (abs_diff <= 0.5235988f) {
            ctrl->motion_state = 3;
            ctrl->motion_timer = 0;
        } else {
            max_turn = (boss_lunge_max_turn_deg * 3.1415927410125732f) / 180.0f;
            if (max_turn <= abs_diff) {
                yaw_diff = (yaw_diff > 0.0f) ? max_turn : -max_turn;
            }
            ctrl->turn_yaw_step = yaw_diff;
            ctrl->motion_duration = 0x2E;
            ctrl->turn_start_yaw = actor->rot[1];
            collision_w42_d_play_channel_anim_a(ctrl);
            entity_w44_e_set_forward_velocity(ctrl, boss_lunge_speed);
            ctrl->motion_state++;
            ctrl->motion_timer = 0;
        }
        break;
    case 1:
        actor->rot[1] = ctrl->turn_start_yaw;
        turn_frac = entity_act_d_sin_quarter_turn(ctrl->motion_timer, ctrl->motion_duration);
        actor->rot[1] += ctrl->turn_yaw_step * turn_frac;
        entity_w31_d_move_forward_xz_velocity(ctrl, boss_lunge_accel, boss_lunge_max_speed);
        if (ctrl->motion_timer >= ctrl->motion_duration) {
            ctrl->motion_state = 5;
            actor->rot[1] = ctrl->turn_start_yaw + ctrl->turn_yaw_step;
        }
        break;
    case 2:
        break;
    case 3:
        entity_w44_e_set_forward_velocity(ctrl, boss_lunge_speed);
        collision_w42_d_play_channel_anim_a(ctrl);
        ctrl->motion_timer = 0;
        ctrl->motion_state++;
        break;
    case 4:
        entity_w31_d_turn_toward_target(ctrl, boss_lunge_chase_turn_rate);
        entity_w31_d_move_forward_xz_velocity(ctrl, boss_lunge_accel, boss_lunge_max_speed);
        if (ctrl->motion_timer >= 0x2E) {
            ctrl->motion_state++;
        }
        break;
    case 5:
        entity_play_sfx_channel_default(ctrl, 2);
        ctrl->motion_state++;
        /* fallthrough */
    case 6:
        if (collision_w31_f_is_channel_anim_finished(ctrl) != 0) {
            ctrl->motion_state = 0;
        }
        break;
    }
}

s32 collision_orbit_part_step(CollisionOrbitCtrl *ctrl, CollisionMotionActor *actor) {
    s32 finished;
    s32 motion_state;
    s32 next_timer;
    f32 next_speed;

    finished = 0;
    motion_state = ctrl->motion_state;
    next_timer = ctrl->motion_timer + 1;

    switch (motion_state) {
    case 0:
        motion_state = 1;
        ctrl->orbit_speed = orbit_init_speed;
        collision_w42_d_play_channel_anim_a(ctrl);
        /* fallthrough */
    case 1:
        next_speed = ctrl->orbit_speed + orbit_accel;
        if (next_speed < orbit_min_cruise_speed) {
            next_speed = orbit_min_cruise_speed;
        }
        ctrl->orbit_speed = next_speed;
        if (next_timer >= (s32)orbit_spin_duration_ticks) {
            motion_state++;
        }
        break;
    case 2:
        if (collision_w31_f_is_channel_anim_finished(ctrl) == 0) {
            if (actor->model->bones[2].state_id == 0x2E) {
                entity_play_sfx_channel_default(ctrl, 2);
            }
            ctrl->orbit_speed *= orbit_speed_decay;
        } else {
            motion_state = 0;
            next_timer = 0;
            finished = 1;
        }
        break;
    }

    ctrl->orbit_angle += ctrl->orbit_speed;
    collision_orbit_update_pose(ctrl, actor);
    if (ctrl->voice_id != 0x50) {
        ring_update_prompt_param(ctrl->voice_id, (s32)((ctrl->orbit_speed * 127.0f) / orbit_min_cruise_speed), -1.0f);
    }
    ctrl->motion_timer = next_timer;
    ctrl->motion_state = motion_state;
    return finished;
}

void collision_orbit_update_pose(CollisionOrbitCtrl *ctrl, CollisionMotionActor *actor) {
    CollisionStagePropSlot *prop_slots;
    f32 orbit_period;
    f32 wrapped_angle;
    f32 orbit_phase;
    f32 trig_angle;
    f32 actor_yaw;
    f32 prop_yaw;

    orbit_period = ctrl->orbit_period;
    wrapped_angle = ctrl->orbit_angle - ((f32)(s32)(ctrl->orbit_angle / orbit_period) * orbit_period);
    ctrl->orbit_angle = wrapped_angle;

    orbit_phase = ((wrapped_angle / orbit_period) * 6.2831854820251465f) + -3.1415927410125732f;
    trig_angle = 1.5707963705062866f - orbit_phase;

    actor->pos[0] = ctrl->spawn_pos[0] - (ctrl->orbit_radius * cosf(trig_angle));
    actor->pos[2] = ctrl->spawn_pos[2] - (ctrl->orbit_radius * sinf(trig_angle));

    actor_yaw = orbit_phase + 1.7453292608261108f;
    while (3.1415927410125732f < actor_yaw) {
        actor_yaw -= 6.2831854820251465f;
    }
    while (actor_yaw < -3.1415927410125732f) {
        actor_yaw += 6.2831854820251465f;
    }
    actor->rot[1] = actor_yaw;

    prop_slots = (CollisionStagePropSlot *)(s64)stage_prop_model_slots;
    prop_yaw = orbit_phase + ((orbit_prop_yaw_offset_deg * 3.1415927410125732f) / 180.0f);
    while (3.1415927410125732f < prop_yaw) {
        prop_yaw -= 6.2831854820251465f;
    }
    while (prop_yaw < -3.1415927410125732f) {
        prop_yaw += 6.2831854820251465f;
    }
    prop_slots[0x2E].rot[1] = prop_yaw;
}

void collision_flyer_init_hover_actor(CollisionFlyerCtrl *ctrl) {
    CollisionMotionActor *actor;

    ctrl->wing_angle_a = 0;
    ctrl->wing_angle_b = 0;
    ctrl->wing_dir_a = 1;
    ctrl->wing_dir_b = 1;
    ctrl->voice_active = 0;
    ctrl->patrol_mode = 0;
    ctrl->flags = (u8)((ctrl->flags | 8U) & 0xFCU);
    ctrl->on_damage = collision_w47_h_fall_and_deactivate;
    ctrl->on_update = collision_act_a_wing_flap_update;
    ctrl->on_free_voice = collision_act_a_free_voice;
    collision_act_a_sync_spawn_pos(ctrl);

    actor = ctrl->actor;
    ctrl->move_speed = actor->rot[1];
    actor->model->bones[24].active_flag = 1;
    actor->model->bones[3].active_flag = 1;
    actor->model->bones[4].active_flag = 1;
    actor->model->bones[14].active_flag = 1;
    actor->model->bones[14].euler[0] = 0.0f;
    if (actor->turn_limit == 0.0f) {
        actor->turn_limit = 2000.0f;
    }
    if (actor->range_dist == 0.0f) {
        actor->range_dist = 300.0f;
    }

    if (map_zone_c_is_parent_dead(ctrl) != 0) {
        entity_act_e_deactivate(ctrl);
    } else {
        entity_w31_d_queue_step_handler(ctrl, collision_flyer_hover_patrol_step);
    }
}

void collision_flyer_hover_patrol_step(CollisionFlyerCtrl *ctrl, CollisionMotionActor *actor) {
    f32 move_delta[4];
    f32 view_delta[4];
    f32 peer_delta[4];
    f32 step_scale;
    CollisionFlyerCtrl *nearest_peer;

    if (ctrl->step_state == 0) {
        effect_set_origin(ctrl, ctrl->spawn_pos);
        ctrl->voice_active = 1;
        ctrl->track_flag = 0;
        ctrl->step_state++;
    }

    if (ctrl->track_flag != 0) {
        ctrl->wait_timer--;
        if (ctrl->wait_timer < 0) {
            entity_w31_d_queue_step_handler(ctrl, collision_flyer_chase_step);
            return;
        }
    } else if (collision_w36_b_should_engage_target(ctrl) != 0) {
        ctrl->track_flag = 1;
        ctrl->wait_timer = (s16)entity_rand_range(1, 0x78);
    }

    entity_turn_toward_pos(ctrl, ctrl->spawn_pos, 4.0f);
    entity_world_to_actor_local_neg_xz(view_delta, actor, ctrl->spawn_pos);
    step_scale = entity_rand_range_f32(flyer_hover_step_min, flyer_hover_step_max);
    move_delta[0] = (view_delta[0] > 0.0f) ? step_scale : -step_scale;
    move_delta[1] = flyer_hover_lift_bias + ((view_delta[1] > 0.0f) ? (step_scale * 0.1f) : (-step_scale * 3.0f));
    move_delta[2] = (view_delta[2] > flyer_hover_back_dist) ? (step_scale * 0.2f) : -step_scale;

    if ((view_delta[2] < 300.0f) || (view_delta[2] > 1000.0f)) {
        nearest_peer = entity_w49_c_find_nearest_peer(ctrl, flyer_hover_peer_radius);
        if (nearest_peer != NULL) {
            entity_actor_world_to_local_delta(peer_delta, actor, nearest_peer->velocity);
            if ((peer_delta[0] * move_delta[0]) >= 0.0f) {
                move_delta[0] = -move_delta[0];
            }
        }
    }

    entity_w31_d_move_local_velocity(ctrl, move_delta, 8.0f);
}
