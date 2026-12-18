/* Zone B pursue/cleanup, enemy strafe pursue, beholder steering, and lurker watch/strafe AI. */
#include "common.h"
#include "map/map_enemy_pursue_ai.h"

void map_zone_b_spawn_jump_fx_b(MapZoneBPursueCtrl *ctrl, MapZoneBActor *actor, s32 bone_state) {
    u32 i;

    if (bone_state == 1) {
        entity_play_sfx_channel_default(ctrl, 5);
    }
    for (i = 0; i < 3U; i++) {
        if (bone_state == map_zone_b_jump_fx_bone_states[i]) {
            entity_ctrl_spawn_local_effect(ctrl, 0x90, 3, (f32 *)0x17, actor->rot);
        }
    }
}

void map_zone_b_action_pursue_b(MapZoneBPursueCtrl *ctrl, MapZoneBActor *actor) {
    s32 apply_swoop = 0;
    s16 step_state = ctrl->step_state;
    u16 bone_state;

    switch (step_state) {
    case 0:
        if ((entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) &&
            (entity_w46_h_clamp_and_check_pos(NULL, ctrl, ctrl->target_pos) != 0)) {
            entity_w31_d_call_step_handler(ctrl, map_zone_b_action_attack_b);
            return;
        }
        ctrl->action_timer = 0;
        ctrl->step_state = 1;
        /* fallthrough */
    case 1:
        entity_ctrl_add_forward_xz_vel(ctrl, map_zone_b_pursue_init_speed, map_zone_b_pursue_init_speed);
        apply_swoop = 1;
        ctrl->step_state = 2;
        ctrl->vel_scale = map_zone_b_pursue_glide_drag;
        ctrl->step_timer = 0;
        /* fallthrough */
    case 2:
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 4, 1, 0.4f) != 0) {
            bone_state = actor->model->bones[0].state_id;
            if (bone_state == 3) {
                ctrl->step_state = (s16)bone_state;
                ctrl->vel_scale = map_zone_b_pursue_brake_drag;
            }
        }
        break;
    case 3:
        bone_state = actor->model->bones[0].state_id;
        if (bone_state != 0xA) {
            if (bone_state == 0x1A) {
                ctrl->step_state = 1;
            }
            break;
        }
        entity_ctrl_add_forward_xz_vel(ctrl, map_zone_b_pursue_lunge_speed, map_zone_b_pursue_lunge_speed);
        apply_swoop = 1;
        ctrl->step_state = 4;
        ctrl->vel_scale = map_zone_b_pursue_glide_drag;
        /* fallthrough */
    case 4:
        bone_state = actor->model->bones[0].state_id;
        if (bone_state == 0x14) {
            ctrl->vel_scale = map_zone_b_pursue_brake_drag;
            if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state = 5;
            }
            bone_state = actor->model->bones[0].state_id;
        }
        if (bone_state == 0x1A) {
            ctrl->step_state = 1;
        }
        break;
    case 5:
        if (entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 4, 0, 0.4f) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_zone_b_action_attack_b);
        }
        break;
    }

    ctrl->action_timer += 1;
    entity_w31_d_scale_velocity_and_move(ctrl, ctrl->vel_scale);
    if (apply_swoop != 0) {
        if ((ctrl->prev_step_fn != map_zone_b_action_swoop_b) ||
            (ctrl->action_timer > (s32)map_zone_b_swoop_reentry_frames)) {
            entity_w41_b_set_band_step_handler(
                ctrl,
                map_zone_b_action_swoop_b,
                map_zone_b_action_swoop_b,
                NULL,
                map_zone_b_action_attack_b,
                NULL
            );
        }
    } else {
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
    }
}

void map_zone_b_cleanup_b(MapZoneBPursueCtrl *ctrl, MapZoneBActor *actor) {
    if (actor->pos[1] > 0.0f) {
        actor->pos[1] = 0.0f;
    }
    ctrl->jump_height = 0.0f;
    entity_act_c_step_ctrl(ctrl, actor);
}

void map_enemy_strafe_pursue(MapEnemyStrafeCtrl *ctrl, MapEnemyStrafeActor *actor) {
    s16 step_state = ctrl->step_state;
    s32 orbit_timer = ctrl->orbit_switch_timer - 1;
    f32 strafe_dir;
    s32 screen_pos[4];

    ctrl->orbit_total_timer += 1;
    ctrl->orbit_switch_timer = orbit_timer;

    switch (step_state) {
    case 0:
        if (ctrl->entity_id != 0x1F) {
            entity_w31_d_call_step_handler(ctrl, map_w31_c_state_ambush);
            return;
        }
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->anim_sub = 0;
        ctrl->strafe_blocked_timer = 0;
        ctrl->orbit_total_timer = 0;
        ctrl->orbit_switch_timer = entity_rand_range(0xF0, 0x168);
        ctrl->orbit_dist = map_enemy_strafe_orbit_radius;
        if (entity_act_d_rand_percent() >= 0x33) {
            enemy_set_orbit_dir(ctrl, 1.0f);
        } else {
            enemy_set_orbit_dir(ctrl, -1.0f);
        }
        ctrl->step_state = 1;
        /* fallthrough */
    case 1:
        ctrl->step_timer = 0;
        ctrl->approach_timer = 0;
        ctrl->action_timer = entity_rand_range(0x1E, 0x78);
        ctrl->step_state = 2;
        /* fallthrough */
    case 2:
        map_w46_a_strafe_orbit_step(ctrl, ctrl->orbit_dist);
        if (ctrl->orbit_total_timer >= 0x79) {
            if ((entity_ctrl_get_target_band(ctrl) == 0) || (entity_ctrl_get_target_band(ctrl) == 2)) {
                ctrl->step_state = 3;
                return;
            }
        }
        if ((ctrl->collision_flags & 1) && (ctrl->approach_timer >= 0x3D)) {
            ctrl->strafe_blocked_timer += 1;
            if (ctrl->strafe_blocked_timer >= 0x1E) {
                ctrl->step_state = 3;
                return;
            }
        }
        ctrl->approach_timer += 1;
        ctrl->orbit_switch_timer -= 1;
        if (entity_w47_d_project_check_bounds(actor->pos, 0x12C, 0x64) == 0) {
            if (ctrl->approach_timer >= 0x1F) {
                ctrl->step_state = 3;
            }
            return;
        }
        if ((enemy_check_strafe_input(ctrl) != 0) &&
            ((ctrl->step_timer == (s32)map_enemy_strafe_check_tick_a) ||
             (ctrl->step_timer == (s32)map_enemy_strafe_check_tick_b))) {
            if (pad_buttons_held.raw & 0x20) {
                strafe_dir = 1.0f;
            } else if (pad_buttons_held.raw & 0x80) {
                strafe_dir = -1.0f;
            } else {
                strafe_dir = 0.0f;
            }
            if (((ctrl->orbit_dir * strafe_dir) > 0.0f) &&
                (entity_act_d_rand_percent() <= (s32)map_enemy_strafe_evade_chance)) {
                ctrl->step_state = 3;
                return;
            }
        }
        ctrl->action_timer -= 1;
        if (ctrl->action_timer < 0) {
            ctrl->step_state = 3;
        }
        break;
    case 3:
        if (orbit_timer < 0) {
            if (ctrl->orbit_dist == 0.0f) {
                ctrl->orbit_dist = map_enemy_strafe_orbit_radius;
            } else {
                ctrl->orbit_dist = 0.0f;
            }
            ctrl->orbit_switch_timer = entity_rand_range(0x12C, 0x1A4);
        }
        if (enemy_update_strafe_approach(ctrl) != 0) {
            if (entity_w41_b_set_band_step_handler(
                    ctrl,
                    enemy_leap_pursue,
                    NULL,
                    map_w46_f_leap_approach,
                    NULL,
                    NULL
                ) == NULL) {
                entity_act_h_project_fixed4_check_z(screen_pos, actor->pos);
                if ((screen_pos[2] > 0) && (ctrl->strafe_blocked_timer < 0x1E) &&
                    ((ctrl->orbit_dir * (f32)screen_pos[0]) > 0.0f) &&
                    (entity_act_d_rand_percent() < 0x14)) {
                    enemy_set_orbit_dir(ctrl, ctrl->orbit_dir);
                    ctrl->anim_sub = 0;
                } else {
                    enemy_flip_orbit_dir(ctrl);
                    ctrl->anim_sub = 1;
                }
                ctrl->step_state = 1;
            }
        }
        break;
    }
}

void map_step_wrapped_deg_angle(f32 *angle_out, f32 *rate_in, f32 max_deg) {
    f32 rate = *rate_in;
    f32 clamped = max_deg;
    f32 angle;

    if (rate < -max_deg) {
        clamped = -max_deg;
    } else if (rate <= max_deg) {
        clamped = rate;
    }

    angle = *angle_out + ((clamped * 3.1415927410125732f) / 180.0f);
    *angle_out = angle;
    if (angle > 3.1415927410125732f) {
        do {
            angle -= 6.2831854820251465f;
        } while (angle > 3.1415927410125732f);
        *angle_out = angle;
    }
    angle = *angle_out;
    if (angle < -3.1415927410125732f) {
        do {
            angle += 6.2831854820251465f;
        } while (angle < -3.1415927410125732f);
        *angle_out = angle;
    }
    *rate_in = clamped;
}

void map_beholder_hover_steer(MapBeholderHoverCtrl *ctrl, void *actor) {
    f32 local_dir[4];
    f32 accel[4];
    s32 i;

    entity_world_to_actor_local_neg_xz(local_dir, actor, ctrl->target_pos);
    for (i = 0; i < 3; i++) {
        accel[i] = (local_dir[i] >= 0.0f) ? ctrl->hover_accel_x : -ctrl->hover_accel_x;
    }

    if (accel[0] < 0.0f) {
        ctrl->hover_vel_x -= ctrl->hover_accel_y;
    } else {
        ctrl->hover_vel_x += ctrl->hover_accel_y;
    }

    if (accel[2] < 0.0f) {
        ctrl->hover_vel_y -= ctrl->hover_accel_y;
    } else {
        ctrl->hover_vel_y += ctrl->hover_accel_y;
    }

    entity_w31_d_move_local_velocity(ctrl, accel, ctrl->hover_lift);
}

void map_lurker_action_watch(MapBehavCtrl *ctrl, MapBehavActor *actor) {
    f32 angle;
    f32 wrapped;
    f32 delta;

    ctrl->turn_step += 1;
    if (ctrl->step_state == 0) {
        ctrl->turn_step = 0;
        ctrl->step_state = 1;
    }
    if (entity_w41_b_set_band_step_handler(
            ctrl,
            map_lurker_action_attack,
            map_lurker_action_ready_spit,
            map_lurker_action_ready_spit,
            NULL,
            NULL
        ) != NULL) {
        return;
    }

    entity_act_c_blend_or_play(ctrl, 1, 0xD, ctrl->turn_step, 0x14, 0.15f, 1);
    switch (ctrl->step_state) {
    case 1:
        entity_act_c_blend_or_play(ctrl, 0, 0xD, ctrl->step_timer, 0x1E, 0.1f, 1);
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) >= 0.1745329350233078f) {
            ctrl->step_state = 2;
            ctrl->target_yaw = actor->rot[1];
            ctrl->step_timer = 0;
            ctrl->turn_alt_step = 0;
        } else {
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
        }
        break;
    case 2:
        if (entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 6, 0.2f, 0) != 0) {
            angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + 6.2831854820251465f;
            wrapped = angle - ((s32)(angle / 6.2831854820251465f) * 6.2831854820251465f);
            delta = entity_act_h_wrap_angle_diff(wrapped - 3.1415927410125732f, ctrl->target_yaw);
            ctrl->turn_alt_step += 1;
            if (entity_lerp_actor_yaw(ctrl, ctrl->turn_alt_step, 0x14, ctrl->target_yaw, delta) != 0) {
                ctrl->step_state = 1;
                ctrl->step_timer = 0;
            }
        }
        break;
    }
}

void map_lurker_action_strafe(MapBehavCtrl *ctrl, MapBehavActor *actor) {
    f32 strafe_sign;
    f32 blend_speed;

    if (ctrl->step_state == 0) {
        map_stalker_alloc_voice(ctrl);
        ctrl->step_state += 1;
    }
    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    if (entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, NULL, NULL, NULL, NULL) != NULL) {
        return;
    }

    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, ctrl->actor->pos) != 0) {
        strafe_sign = entity_w36_h_anchor_side_sign(ctrl);
    } else {
        strafe_sign = entity_calc_anchor_strafe_sign(ctrl, 0);
    }

    blend_speed = 0.25f;
    entity_act_c_blend_or_play(ctrl, 1, 0xA, ctrl->step_timer, 0xA, blend_speed, 1);
    entity_act_c_blend_or_play(ctrl, 0, 0xB, ctrl->step_timer, 0xA, blend_speed, 0);
    entity_actor_move_strafe(actor, strafe_sign * map_lurker_strafe_speed, -map_lurker_retreat_speed);
    if (entity_act_c_is_anim_finished(actor, 0, 0xB) != 0) {
        entity_w41_b_set_band_step_handler(
            ctrl,
            map_lurker_action_attack,
            map_w49_d_lurker_spit,
            map_w49_d_lurker_spit,
            map_w49_d_lurker_spit,
            map_lurker_action_watch
        );
    }
}
