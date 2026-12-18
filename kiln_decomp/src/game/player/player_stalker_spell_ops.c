/* Stalker alert/orbit/facing AI and player projectile/ground-stream spell handlers. */
#include "common.h"
#include "player/player_stalker_spell_ops.h"
#include <math.h>
#include <stdlib.h>

static f32 player_stalker_calc_opposite_yaw_diff(f32 yaw, f32 actor_yaw) {
    f32 wrapped = yaw + 6.2831854820251465f;

    wrapped -= (f32)(s32)(wrapped / 6.2831854820251465f) * 6.2831854820251465f;
    return entity_act_h_wrap_angle_diff(wrapped - 3.1415927410125732f, actor_yaw);
}

static f32 player_spell_wrap_angle_pi(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

void player_stalker_alert_rise(PlayerStalkerCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        entity_play_sfx_channel_default(ctrl, 3);
        ctrl->step_state += 1;
    }
    entity_motion_op_b890(ctrl, 0xF, ctrl->step_timer, 0xA, 1, 0.2f);
    if ((entity_w41_b_set_band_step_handler(ctrl, player_stalker_orbit_chase, player_stalker_orbit_chase,
                                            NULL, NULL, player_stalker_idle) == NULL) &&
        (ctrl->step_timer >= 0x1F)) {
        entity_w41_b_set_band_step_handler(ctrl, player_stalker_orbit_chase, player_stalker_orbit_chase,
                                           player_stalker_orbit_chase, player_stalker_idle, player_stalker_idle);
    }
}

void player_stalker_orbit_chase(PlayerStalkerCtrl *ctrl, PlayerStalkerActor *actor) {
    f32 goal_pos[4];
    f32 to_target[4];
    f32 *target_pos;
    f32 *target_rot;
    f32 orbit_angle;
    f32 goal_z;
    u16 bone_state;
    s32 next_timer;
    s32 band;

    if (ctrl->step_state == 0) {
        f32 max_yaw_step;

        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 5, 1, 0.3f) == 0) {
            return;
        }
        ctrl->action_timer = entity_rand_range((s32)player_stalker_chase_min_frames, (s32)player_stalker_chase_max_frames);
        max_yaw_step = (stalker_chase_init_turn_deg * 3.1415927410125732f) / 180.0f;
        ctrl->forward_speed = 0.0f;
        ctrl->yaw_step = entity_act_h_rand_signed_range_f32(max_yaw_step, max_yaw_step);
        if (entity_act_d_rand_percent() < 0x14) {
            entity_play_sfx_channel_default(ctrl, 3);
        }
        ctrl->step_state += 1;
    }

    target_rot = ctrl->target_rot;
    target_pos = ctrl->target_pos;
    orbit_angle = 1.5707963705062866f - target_rot[1];
    ctrl->goal_x = target_pos[0] - (player_stalker_orbit_offset_dist * cosf(orbit_angle));
    goal_z = target_pos[2] - (player_stalker_orbit_offset_dist * sinf(1.5707963705062866f - ctrl->target_rot[1]));
    ctrl->goal_z = goal_z;
    goal_pos[0] = ctrl->goal_x;
    goal_pos[1] = actor->pos[1];
    goal_pos[2] = goal_z;
    goal_pos[3] = 0.0f;

    if (player_stalker_orbit_arrive_dist < Vec_DistanceXZ(actor->pos, goal_pos)) {
        f32 yaw_diff = player_stalker_calc_opposite_yaw_diff(entity_calc_xz_yaw(actor->pos, goal_pos), actor->rot[1]);
        f32 turn_delta = (yaw_diff >= 0.0f) ? stalker_chase_turn_accel_deg : -stalker_chase_turn_accel_deg;

        map_accel_clamped_turn_rate(&ctrl->yaw_step, turn_delta, player_stalker_turn_rate_max);
    } else {
        f32 forward_dot;

        Vector_Subtract(to_target, ctrl->target_pos, actor->pos);
        forward_dot = (to_target[0] * actor->world_mat[2][0]) + (to_target[2] * actor->world_mat[2][2]);
        if (forward_dot >= 0.0f) {
            PlayerStalkerCtrl *peer = entity_w49_c_find_nearest_peer(ctrl, player_stalker_peer_avoid_dist);

            if (peer != NULL) {
                f32 yaw_diff = player_stalker_calc_opposite_yaw_diff(entity_calc_xz_yaw(actor->pos, peer->actor->pos), actor->rot[1]);
                f32 turn_delta = (yaw_diff >= 0.0f) ? -stalker_chase_turn_accel_deg : stalker_chase_turn_accel_deg;

                map_accel_clamped_turn_rate(&ctrl->yaw_step, turn_delta, player_stalker_turn_rate_max);
            } else {
                map_decay_clamped_turn_rate(&ctrl->yaw_step, player_stalker_turn_damp_scale, stalker_chase_init_turn_deg);
            }
        } else {
            f32 yaw_diff = player_stalker_calc_opposite_yaw_diff(entity_calc_xz_yaw(actor->pos, ctrl->target_pos), actor->rot[1]);
            f32 turn_delta = (yaw_diff >= 0.0f) ? -stalker_chase_turn_accel_deg : stalker_chase_turn_accel_deg;

            map_accel_clamped_turn_rate(&ctrl->yaw_step, turn_delta, player_stalker_turn_rate_max);
        }
    }

    bone_state = actor->model->bones[0].state_id;
    if ((bone_state == 0) || (bone_state == 0xA)) {
        ctrl->forward_speed = player_stalker_chase_speed;
    } else {
        ctrl->forward_speed *= player_stalker_speed_decay;
    }

    actor->rot[1] += ctrl->yaw_step;
    while (actor->rot[1] > 3.1415927410125732f) {
        actor->rot[1] -= 6.2831854820251465f;
    }
    while (actor->rot[1] < -3.1415927410125732f) {
        actor->rot[1] += 6.2831854820251465f;
    }

    entity_w44_e_set_forward_velocity(ctrl, ctrl->forward_speed);
    Vector_Add(actor->pos, actor->pos, ctrl->velocity);

    next_timer = ctrl->action_timer - 1;
    ctrl->action_timer = next_timer;
    if ((next_timer >= 0) || (entity_motion_op_ba30(actor, 1) == 0)) {
        return;
    }

    actor->anim_flags &= 0xFE;
    band = entity_ctrl_get_target_band(ctrl);
    switch (band) {
    case 3:
        entity_w31_d_queue_step_handler(ctrl, map_w48_b_stalker_spit_attack);
        break;
    case 4:
        entity_w31_d_queue_step_handler(ctrl, player_stalker_hover_pause);
        break;
    default:
        if ((band >= 0) && (band < 4)) {
            f32 yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
            f64 abs_yaw_diff = (f64)yaw_diff;

            if (abs_yaw_diff < 0.0) {
                abs_yaw_diff = -abs_yaw_diff;
            }
            if ((abs_yaw_diff < 2.792526960372925) && (abs_yaw_diff > 0.3490658700466156)) {
                entity_w31_d_queue_step_handler(ctrl, player_stalker_hover_pause);
            } else if (entity_act_d_rand_percent() < 0x14) {
                entity_w31_d_queue_step_handler(ctrl, player_stalker_face_target);
            } else if (entity_motion_op_ba30(actor, 1) != 0) {
                entity_w31_d_queue_step_handler(ctrl, player_stalker_hover_pause);
            }
        }
        break;
    }
}

void player_stalker_face_target(PlayerStalkerCtrl *ctrl) {
    f32 yaw_diff;
    f64 abs_yaw_diff;
    s32 anim_id;

    if (entity_w41_b_set_band_step_handler(ctrl, player_stalker_orbit_chase, player_stalker_orbit_chase,
                                           NULL, NULL, NULL) != NULL) {
        return;
    }

    if (ctrl->step_state == 0) {
        ctrl->action_timer = -1;
        ctrl->step_state += 1;
    }

    yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
    abs_yaw_diff = (f64)yaw_diff;
    if (abs_yaw_diff < 0.0) {
        abs_yaw_diff = -abs_yaw_diff;
    }

    anim_id = 0xC;
    if (abs_yaw_diff > 1.7453292608261108) {
        anim_id = (yaw_diff > 0.0f) ? 0xD : 0xE;
    }

    if (anim_id != ctrl->action_timer) {
        ctrl->step_timer = 0;
        ctrl->action_timer = anim_id;
        ctrl->wait_timer = (u16)entity_rand_range(0x1E, 0xB4);
    }

    if (entity_motion_op_b890(ctrl, ctrl->action_timer, ctrl->step_timer, 0xF, 0, 0.3f) != 0) {
        ctrl->wait_timer -= 1;
        if ((s16)ctrl->wait_timer < 0) {
            entity_w41_b_set_band_step_handler(ctrl, player_stalker_orbit_chase, player_stalker_orbit_chase,
                                               player_stalker_orbit_chase, map_w48_b_stalker_spit_attack,
                                               player_stalker_idle);
        }
    }
}

void player_spell_proj_init(PlayerSpellEffect *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 1;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->vel, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1FB, 0x2D006C, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0x33;
        spell->timer = 0x33U;
    }
}

void player_spell_proj_fly(PlayerSpellEffect *spell) {
    PlayerSpellVec4 scale;
    PlayerSpellVec4 color;
    scale = effect_scale_half_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    switch (effect_check_spell_hit(spell, 2, 0.8f)) {
    case 0x100:
    case 0x200:
    case 1:
        sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        spell->active_flag = 0;
        spell->state = 2;
        spell->timer = 2U;
        break;
    case 0:
        effect_particle_params.ctrl = 0x100000U;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_spawn_particle(0x5E, 0xA, spell->pos, spell->vel, scale.vec, color.vec);
        if ((spell->timer & 7U) == 0) {
            effect_particle_params.life = 0x10;
            effect_particle_params.fade = 4;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.param_0C = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_04 = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
            menu_spell_get_palette_color(color.vec, 4, 0.0f);
            scale.vec[0] = 2.0f;
            effect_spawn_particle(0x5F, 0x12, spell->pos, spell->vel, scale.vec, color.vec);
        }
        break;
    }
}

void player_spell_proj_impact(PlayerSpellEffect *spell) {
    PlayerSpellVec4 scale;
    PlayerSpellVec4 color;
    f32 floor_y;
    effect_particle_params.life = 0x40;
    scale = effect_scale_half_rgba_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.fade = 0x20;
    effect_particle_params.param_08 = 0;
    effect_particle_params.ctrl = 0;
    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.param_0C = (s32)((f32)(s32)floor_y - 25.0f);
    } else {
        effect_particle_params.param_0C = 0xF423F;
    }
    effect_particle_extra.color[0] = 2.0f;
    effect_particle_extra.param_00 = 4.0f;
    effect_particle_extra.param_10 = 0.0f;
    effect_particle_extra.color[2] = 2.0f;
    effect_particle_extra.color[1] = 2.0f;

    spell->vel[0] = -spell->vel[0];
    spell->vel[1] = player_spell_wrap_angle_pi(spell->vel[1] + 3.1415927410125732f);
    effect_spawn_particle(0x5E, 0x21, spell->pos, spell->vel, scale.vec, color.vec);
}

void player_spell_ground_stream_init(PlayerSpellEffect *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 1;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->vel, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        spell->state = 1;
        spell->timer = 0x83U;
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F7, 0x3C006C, spell->pos, 2560.0f);
        spell->max_timer = (s32)spell->timer;
    }
}

void player_spell_ground_stream_update(PlayerSpellEffect *spell) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerSpellVec4 scale;
    PlayerSpellVec4 color;
    s32 hit_result;
    s32 i;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);

    if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }
    if (effect_spell_move_ground_fn(spell) == 1) {
        spell->timer = 1U;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        return;
    }

    hit_result = effect_check_spell_hit(spell, 2, 1.2f);
    switch (hit_result) {
    case 0x100:
        spell->timer = 1U;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        return;
    case 0x200:
    case 1:
        spell->state = 2;
        spell->timer = 2U;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        break;
    default:
        break;
    }

    if ((game_frame_counter & 7U) == 0) {
        f32 pitch;
        f32 yaw;

        effect_particle_params.fade = 8;
        effect_particle_extra.param_00 = 100.0f;
        effect_particle_params.life = 8;
        pitch = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.3926991f) + 1.3744468688964844f;
        yaw = (spell->vel[1] - 0.7853982f) + ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 1.5707963705062866f);
        spawn_vel[0] = player_spell_wrap_angle_pi(pitch);
        spawn_vel[1] = player_spell_wrap_angle_pi(yaw);

        spawn_pos[0] = spell->pos[0] + (25.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 50.0f));
        spawn_pos[1] = spell->pos[1] + (25.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 50.0f));
        spawn_pos[2] = spell->pos[2] + (25.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 50.0f));
        (void)rand();

        effect_particle_params.ctrl = 0x100000U;
        color.vec[0] = 128.0f;
        color.vec[1] = 128.0f;
        color.vec[2] = 128.0f;
        color.vec[3] = 128.0f;
        scale.vec[0] = 1.0f;
        scale.vec[1] = 1.0f;
        scale.vec[2] = 1.0f;
        effect_spawn_particle(0x60, 0x33, spawn_pos, spawn_vel, scale.vec, color.vec);

        effect_particle_params.ctrl = 0x100000U;
        effect_particle_params.life = 0x20;
        effect_particle_params.fade = 0;
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        scale.vec[0] = 2.0f;
        scale.vec[1] = 2.0f;
        scale.vec[2] = 2.0f;
        spawn_vel[0] = 0.0f;
        spawn_vel[2] = 0.0f;
        spawn_vel[1] = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f);
        effect_spawn_particle(0x5C, 0xA, spawn_pos, spawn_vel, scale.vec, color.vec);

        effect_particle_params.life = 0x1E;
        effect_particle_params.param_08 = (s32)spell->pos[1];
        effect_particle_params.fade = 0xA;
        effect_particle_extra.param_00 = 1.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_04 = -0.03333333507180214f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_10 = 25.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        scale.vec[0] = 2.0f;
        scale.vec[1] = 1.5f;
        spawn_vel[0] = 0.0f;

        for (i = 0; i < 3; i += 1) {
            f32 ring_angle = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f) - 3.1415927410125732f;
            s32 table_idx = (s32)((ring_angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;

            spawn_vel[1] = ring_angle;
            spawn_vel[2] = 0.0f;
            Vector_Copy(spawn_pos, spell->pos);
            spawn_pos[0] -= sin_cos_table[table_idx] * 32.0f;
            spawn_pos[2] -= sin_cos_table[table_idx + 0x400] * 32.0f;
            effect_spawn_particle(0xC, 0x2C, spawn_pos, spawn_vel, scale.vec, color.vec);
            spawn_vel[0] = 0.0f;
        }
    }
}
