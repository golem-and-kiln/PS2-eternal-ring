/* Player movement, camera look, spell casting, and weapon swing input processing. */
#include "common.h"
#include "core/player_input_and_actions.h"
#include <stdint.h>

static f32 wrap_angle_pi(f32 angle);
static void step_ramp_clamped(s32 *ramp, s32 delta, s32 min_val, s32 max_val);
static void decay_ramp_toward_zero(s32 *ramp);
static f32 scale_pressure_axis(u8 pressure, f32 signed_scale, f32 inv_sensitivity,
                               u8 *move_flags, u8 flag_bit);
static void read_pressure_buttons(u8 control_scheme, CorePlayerInputPressures *out_pressures);
static void update_digital_directional_input(s32 held_buttons, f32 *rot_delta, f32 *local_move);
static void update_pressure_directional_input(s32 held_buttons, const CorePlayerInputPressures *pressures,
                                              f32 inv_sensitivity, f32 *rot_delta, f32 *local_move);
static void update_camera_script_override(f32 *local_move, f32 *rot_delta);
static void update_velocity_and_rotation(const f32 *local_move, const f32 *rot_delta, f32 *move_vec);
static void update_recoil_tap_state(void);
static u16 compute_support_ring_mask(const CorePlayerInputSpellEntry *spell_entry);
static void update_spell_cast_and_cycle(s32 held_buttons);
static void update_weapon_swing_input(s32 held_buttons);

void core_update_player_input(void) {
    sceVu0FVECTOR world_move = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0FVECTOR local_move = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0FVECTOR rot_delta = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0FVECTOR move_vec;
    sceVu0FVECTOR neg_cam_pos;
    sceVu0FVECTOR eye_offset;
    sceVu0FVECTOR pull_vec;
    sceVu0FMATRIX rot_mat;
    CorePlayerInputPressures pressures = {0};
    f32 sensitivity;
    f32 inv_sensitivity;
    f32 yaw_pi;
    f32 neg_pitch;
    f32 dist_xz;
    s32 held_buttons;
    s32 double_step;

    player_render_work.move_accel[0] = 0.2f;
    player_render_work.move_accel[2] = 0.2f;
    player_render_work.rot_accel[0] = 0.0006f;
    player_render_work.rot_accel[1] = 0.0008f;
    player_render_work.move_flags = 0U;

    Vector_Copy(player_actor_data.pos, game_camera.pos);
    Vector_Copy(player_actor_data.rot, game_camera.rot);
    player_actor_data.pos[1] = player_render_work.eye_height_offset;

    if (player_render_work.input_lock_timer != 0) {
        player_render_work.input_lock_timer--;
    }

    if (player_render_work.death_seq_counter != 0) {
        core_update_player_camera_collision();
        return;
    }

    sensitivity = pad_pressure_sensitivity_table[game_work_state.analog_sensitivity];
    inv_sensitivity = 1.0f / sensitivity;
    player_render_work.analog_scale_max = sensitivity;

    if (player_render_work.pad_mode == PAD_MODE_PRESSURE) {
        read_pressure_buttons(game_work_state.control_scheme, &pressures);
    }

    held_buttons = (s32)pad_buttons_held.raw;
    if (game_work_state.clock_pause_b == 0 && player_render_work.input_lock_timer == 0) {
        if (player_render_work.pad_mode != PAD_MODE_PRESSURE) {
            update_digital_directional_input(held_buttons, rot_delta, local_move);
        } else {
            update_pressure_directional_input(held_buttons, &pressures, inv_sensitivity,
                                              rot_delta, local_move);
        }
    }

    if (player_render_work.cam_active != 0) {
        update_camera_script_override(local_move, rot_delta);
    }

    update_velocity_and_rotation(local_move, rot_delta, move_vec);

    if (game_work_state.clock_pause_b == 0 && player_render_work.input_lock_timer == 0) {
        update_recoil_tap_state();
    }

    if (game_work_state.slow_timer != 0) {
        Vector_Scale(player_render_work.rot_vel, player_render_work.rot_vel, 0.5f);
        Vector_Scale(move_vec, move_vec, 0.5f);
    }

    game_camera.rot[0] += player_render_work.rot_vel[0];
    game_camera.rot[1] += player_render_work.rot_vel[1];

    if (held_buttons & PAD_CROSS) {
        double_step = 0;
    } else {
        double_step = 1;
        Vector_Scale(move_vec, move_vec, 2.0f);
    }

    if (game_camera.rot[0] > 1.0f) {
        game_camera.rot[0] = 1.0f;
    }
    if (game_camera.rot[0] < -1.0f) {
        game_camera.rot[0] = -1.0f;
    }

    game_camera.rot[1] = wrap_angle_pi(game_camera.rot[1]);
    yaw_pi = wrap_angle_pi(CORE_PI_VALUE - game_camera.rot[1]);
    neg_pitch = -game_camera.rot[0];

    sceVu0RotMatrixY(rot_mat, identity_matrix, -yaw_pi);
    Vector_ApplyMatrix(world_move, (f32 *)rot_mat, move_vec);

    if (player_render_work.cam_active != 0) {
        if (player_render_work.cam_mode_flag & 2U) {
            Vector_Subtract(pull_vec, game_camera.pos, player_render_work.cam_target_pos);
            pull_vec[1] = 0.0f;
            sceVu0Normalize(pull_vec, pull_vec);
            dist_xz = Vec_DistanceXZ(game_camera.pos, player_render_work.cam_target_pos);
            if (dist_xz < -0.01f || dist_xz > 0.01f) {
                player_render_work.move_flags |= 0x22U;
            }
            Vector_Scale(pull_vec, pull_vec,
                         (dist_xz < player_render_work.cam_move_speed) ? dist_xz : player_render_work.cam_move_speed);
            world_move[0] -= pull_vec[0];
            world_move[2] -= pull_vec[2];
        }
        double_step = 0;
    }

    player_render_work.eye_height_offset += world_move[1];
    core_step_player_surface_fx();
    if (double_step != 0) {
        core_step_player_surface_fx();
    }

    if (game_work_state.clock_pause_b != 0) {
        if (player_render_work.cam_active != 0) {
            Vector_Add(game_camera.pos, game_camera.pos, world_move);
            if (!(player_render_work.cam_mode_flag & 4U)) {
                if (stage_meta_table[current_stage_id].zone_collision_enabled == 0) {
                    core_resolve_player_stage_collision();
                } else {
                    core_resolve_player_stage_collision_zoned();
                }
            }
        }
    } else {
        Vector_Add(game_camera.pos, game_camera.pos, world_move);
        if (stage_meta_table[current_stage_id].zone_collision_enabled == 0) {
            core_resolve_player_stage_collision();
        } else {
            core_resolve_player_stage_collision_zoned();
        }
    }

    if (player_render_work.on_platform != 0) {
        core_w33_h_apply_platform_delta();
    }

    if (game_work_state.clock_pause_b == 0) {
        update_spell_cast_and_cycle(held_buttons);
    }

    if (!(player_render_work.collision_disabled & 1U) || player_render_work.cam_active != 0) {
        game_camera.pos[1] = (player_render_work.eye_height_offset - player_render_work.height) -
                             player_render_work.eye_drop_offset;
    }

    sceVu0RotMatrixY(view_proj_matrix_a, identity_matrix, yaw_pi);
    sceVu0RotMatrixX(view_proj_matrix_a, view_proj_matrix_a, neg_pitch);
    sceVu0RotMatrixZ(view_proj_matrix_a, view_proj_matrix_a, game_camera.rot[2]);
    sceVu0InversMatrix(player_render_work.camera_matrix, view_proj_matrix_a);

    neg_cam_pos[0] = -game_camera.pos[0];
    neg_cam_pos[1] = -game_camera.pos[1];
    neg_cam_pos[2] = -game_camera.pos[2];
    neg_cam_pos[3] = 1.0f;
    Vector_Copy(eye_offset, neg_cam_pos);
    eye_offset[1] = -player_render_work.eye_height_offset;

    Vector_ApplyMatrix(neg_cam_pos, (f32 *)view_proj_matrix_a, neg_cam_pos);
    Vector_ApplyMatrix(eye_offset, (f32 *)view_proj_matrix_a, eye_offset);
    sceVu0TransMatrix(camera_eye_view_matrix, view_proj_matrix_a, eye_offset);
    sceVu0TransMatrix(view_proj_matrix_a, view_proj_matrix_a, neg_cam_pos);
    sceVu0MulMatrix(world_view_matrix, screen_view_matrix, view_proj_matrix_a);
    sceVu0MulMatrix(camera_eye_view_matrix, screen_view_matrix, camera_eye_view_matrix);

    stage_model_work.pos[0] = game_camera.pos[0];
    stage_model_work.pos[1] = player_render_work.eye_height_offset - 130.0f;
    stage_model_work.pos[2] = game_camera.pos[2];
    stage_model_work.rot[0] = -game_camera.rot[0];
    stage_model_work.rot[1] = game_camera.rot[1];

    if (game_work_state.pad_mode_locked == 0) {
        if (game_work_state.clock_pause_b == 0 && player_render_work.equipped_weapon_id != 0) {
            update_weapon_swing_input(held_buttons);
        } else if (player_render_work.weapon_swing_state != 0) {
            core_update_player_weapon_swing();
        }
    }
}

static f32 wrap_angle_pi(f32 angle) {
    if (angle > CORE_PI_VALUE) {
        angle -= CORE_TWO_PI_VALUE;
    }
    if (angle < -CORE_PI_VALUE) {
        angle += CORE_TWO_PI_VALUE;
    }
    return angle;
}

static void step_ramp_clamped(s32 *ramp, s32 delta, s32 min_val, s32 max_val) {
    s32 next_val;

    next_val = *ramp + delta;
    if (next_val < min_val) {
        next_val = min_val;
    }
    if (next_val > max_val) {
        next_val = max_val;
    }
    *ramp = next_val;
}

static void decay_ramp_toward_zero(s32 *ramp) {
    if (*ramp > 0) {
        (*ramp)--;
    } else if (*ramp < 0) {
        (*ramp)++;
    }
}

static f32 scale_pressure_axis(u8 pressure, f32 signed_scale, f32 inv_sensitivity,
                               u8 *move_flags, u8 flag_bit) {
    f32 scaled;

    if ((s32)pressure < 9) {
        return 0.0f;
    }
    scaled = (f32)(s32)pressure * signed_scale * inv_sensitivity;
    if (signed_scale >= 0.0f) {
        if (scaled > signed_scale) {
            scaled = signed_scale;
        }
    } else if (scaled < signed_scale) {
        scaled = signed_scale;
    }
    *move_flags |= flag_bit;
    return scaled;
}

static void read_pressure_buttons(u8 control_scheme, CorePlayerInputPressures *out_pressures) {
    out_pressures->move_fwd = (u8)pad_report.pad08[0x0A - 8];
    out_pressures->move_back = (u8)pad_report.pad08[0x0B - 8];
    switch (control_scheme) {
    case 0:
        out_pressures->turn_left = (u8)pad_report.pad08[0x13 - 8];
        out_pressures->strafe_left = (u8)pad_report.pad08[0x10 - 8];
        out_pressures->pitch_down = (u8)pad_report.pad08[0x09 - 8];
        out_pressures->pitch_up = (u8)pad_report.pad08[0x08 - 8];
        out_pressures->turn_right = (u8)pad_report.pad08[0x12 - 8];
        out_pressures->strafe_right = (u8)pad_report.pad08[0x11 - 8];
        break;
    case 1:
        out_pressures->turn_left = (u8)pad_report.pad08[0x12 - 8];
        out_pressures->strafe_left = (u8)pad_report.pad08[0x13 - 8];
        out_pressures->pitch_down = (u8)pad_report.pad08[0x09 - 8];
        out_pressures->pitch_up = (u8)pad_report.pad08[0x08 - 8];
        out_pressures->turn_right = (u8)pad_report.pad08[0x10 - 8];
        out_pressures->strafe_right = (u8)pad_report.pad08[0x11 - 8];
        break;
    case 2:
        out_pressures->turn_left = (u8)pad_report.pad08[0x13 - 8];
        out_pressures->strafe_left = (u8)pad_report.pad08[0x09 - 8];
        out_pressures->pitch_down = (u8)pad_report.pad08[0x10 - 8];
        out_pressures->pitch_up = (u8)pad_report.pad08[0x11 - 8];
        out_pressures->turn_right = (u8)pad_report.pad08[0x12 - 8];
        out_pressures->strafe_right = (u8)pad_report.pad08[0x08 - 8];
        break;
    case 3:
        out_pressures->turn_left = (u8)pad_report.pad08[0x12 - 8];
        out_pressures->strafe_left = (u8)pad_report.pad08[0x09 - 8];
        out_pressures->pitch_down = (u8)pad_report.pad08[0x13 - 8];
        out_pressures->pitch_up = (u8)pad_report.pad08[0x11 - 8];
        out_pressures->turn_right = (u8)pad_report.pad08[0x10 - 8];
        out_pressures->strafe_right = (u8)pad_report.pad08[0x08 - 8];
        break;
    }
}

static void update_digital_directional_input(s32 held_buttons, f32 *rot_delta, f32 *local_move) {
    if (held_buttons & player_render_work.pitch_up_mask) {
        step_ramp_clamped(&player_render_work.pitch_ramp, -1, -25, 25);
        player_render_work.move_flags |= 0x08U;
        rot_delta[0] = -0.006f;
    }
    if (held_buttons & player_render_work.pitch_down_mask) {
        step_ramp_clamped(&player_render_work.pitch_ramp, 1, -25, 25);
        player_render_work.move_flags |= 0x08U;
        rot_delta[0] = 0.006f;
    }
    if (held_buttons & player_render_work.turn_left_mask) {
        step_ramp_clamped(&player_render_work.yaw_ramp, 1, -25, 25);
        player_render_work.move_flags |= 0x04U;
        rot_delta[1] = 0.006f;
    }
    if (held_buttons & player_render_work.turn_right_mask) {
        step_ramp_clamped(&player_render_work.yaw_ramp, -1, -25, 25);
        player_render_work.move_flags |= 0x04U;
        rot_delta[1] = -0.006f;
    }
    if (held_buttons & player_render_work.strafe_right_mask) {
        step_ramp_clamped(&player_render_work.strafe_ramp, 1, -20, 20);
        player_render_work.move_flags |= 0x01U;
        local_move[0] = 1.5f;
    }
    if (held_buttons & player_render_work.strafe_left_mask) {
        step_ramp_clamped(&player_render_work.strafe_ramp, -1, -20, 20);
        player_render_work.move_flags |= 0x01U;
        local_move[0] = -1.5f;
    }
    if (held_buttons & player_render_work.move_fwd_mask) {
        step_ramp_clamped(&player_render_work.fwd_ramp, 1, -20, 20);
        player_render_work.move_flags |= 0x02U;
        local_move[2] = 1.5f;
    }
    if (held_buttons & player_render_work.move_back_mask) {
        step_ramp_clamped(&player_render_work.fwd_ramp, -1, -20, 20);
        player_render_work.move_flags |= 0x02U;
        local_move[2] = -1.5f;
    }
}

static void update_pressure_directional_input(s32 held_buttons, const CorePlayerInputPressures *pressures,
                                              f32 inv_sensitivity, f32 *rot_delta, f32 *local_move) {
    rot_delta[0] = 0.0f;
    rot_delta[1] = 0.0f;
    if (held_buttons & player_render_work.pitch_up_mask) {
        step_ramp_clamped(&player_render_work.pitch_ramp, -1, -25, 25);
        rot_delta[0] = scale_pressure_axis(pressures->turn_left, -0.021f, inv_sensitivity,
                                           &player_render_work.move_flags, 0x08U);
    }
    if (held_buttons & player_render_work.pitch_down_mask) {
        step_ramp_clamped(&player_render_work.pitch_ramp, 1, -25, 25);
        rot_delta[0] = scale_pressure_axis(pressures->turn_right, 0.021f, inv_sensitivity,
                                           &player_render_work.move_flags, 0x08U);
    }
    if (held_buttons & player_render_work.turn_left_mask) {
        step_ramp_clamped(&player_render_work.yaw_ramp, 1, -25, 25);
        rot_delta[1] = scale_pressure_axis(pressures->pitch_up, 0.026f, inv_sensitivity,
                                           &player_render_work.move_flags, 0x04U);
    }
    if (held_buttons & player_render_work.turn_right_mask) {
        rot_delta[1] = scale_pressure_axis(pressures->pitch_down, -0.026f, inv_sensitivity,
                                           &player_render_work.move_flags, 0x04U);
    }

    local_move[0] = 0.0f;
    local_move[2] = 0.0f;
    if (held_buttons & player_render_work.strafe_right_mask) {
        step_ramp_clamped(&player_render_work.strafe_ramp, 1, -20, 20);
        local_move[0] = scale_pressure_axis(pressures->strafe_right, 5.5f, inv_sensitivity,
                                            &player_render_work.move_flags, 0x01U);
    }
    if (held_buttons & player_render_work.strafe_left_mask) {
        step_ramp_clamped(&player_render_work.strafe_ramp, -1, -20, 20);
        local_move[0] = scale_pressure_axis(pressures->strafe_left, -5.5f, inv_sensitivity,
                                            &player_render_work.move_flags, 0x01U);
    }
    if (held_buttons & player_render_work.move_fwd_mask) {
        step_ramp_clamped(&player_render_work.fwd_ramp, 1, -20, 20);
        local_move[2] = scale_pressure_axis(pressures->move_fwd, 5.5f, inv_sensitivity,
                                            &player_render_work.move_flags, 0x02U);
    }
    if (held_buttons & player_render_work.move_back_mask) {
        step_ramp_clamped(&player_render_work.fwd_ramp, -1, -20, 20);
        local_move[2] = scale_pressure_axis(pressures->move_back, -5.5f, inv_sensitivity,
                                            &player_render_work.move_flags, 0x02U);
    }
}

static void update_camera_script_override(f32 *local_move, f32 *rot_delta) {
    f32 step_angle;
    f32 dist_xz;

    if (player_render_work.cam_mode_flag & 1U) {
        step_angle = core_step_angle_yaw_towards(game_camera.pos, player_render_work.cam_target_pos,
                                                 game_camera.rot[1], player_render_work.cam_turn_speed);
        if (step_angle < -0.0001f || step_angle > 0.0001f) {
            player_render_work.move_flags |= 0x44U;
        }
        rot_delta[1] += step_angle;

        dist_xz = Vec_DistanceXZ(game_camera.pos, player_render_work.cam_target_pos);
        if (dist_xz < -0.01f || dist_xz > 0.01f) {
            player_render_work.move_flags |= 0x22U;
        }
        local_move[2] += (dist_xz < player_render_work.cam_move_speed) ? dist_xz : player_render_work.cam_move_speed;
    }

    if (player_render_work.cam_look_active != 0) {
        step_angle = core_step_angle_yaw_towards(game_camera.pos, player_render_work.cam_look_pos,
                                                 game_camera.rot[1], player_render_work.cam_turn_speed);
        if (step_angle < -0.0001f || step_angle > 0.0001f) {
            player_render_work.move_flags |= 0x44U;
        }
        rot_delta[1] += step_angle;

        step_angle = core_step_angle_pitch_towards(game_camera.pos, player_render_work.cam_look_pos,
                                                   game_camera.rot[0], player_render_work.cam_turn_speed);
        rot_delta[0] += step_angle;
        if (step_angle < -0.0001f || step_angle > 0.0001f) {
            player_render_work.move_flags |= 0x88U;
        }
    }
}

static void update_velocity_and_rotation(const f32 *local_move, const f32 *rot_delta, f32 *move_vec) {
    u8 move_flags;

    move_flags = player_render_work.move_flags;
    if (player_render_work.pad_mode != PAD_MODE_PRESSURE) {
        if ((move_flags & 1U) && (move_flags & 2U)) {
            player_render_work.move_vel[0] =
                (local_move[0] + (player_render_work.move_accel[0] * (f32)player_render_work.strafe_ramp)) *
                CORE_PI_HALF_SQRT2;
            player_render_work.move_vel[2] =
                (local_move[2] + (player_render_work.move_accel[2] * (f32)player_render_work.fwd_ramp)) *
                CORE_PI_HALF_SQRT2;
        } else {
            if (move_flags & 1U) {
                player_render_work.move_vel[0] =
                    local_move[0] + (player_render_work.move_accel[0] * (f32)player_render_work.strafe_ramp);
            } else {
                decay_ramp_toward_zero(&player_render_work.strafe_ramp);
                player_render_work.move_vel[0] =
                    player_render_work.move_accel[0] * (f32)player_render_work.strafe_ramp;
            }
            if (move_flags & 2U) {
                player_render_work.move_vel[2] =
                    local_move[2] + (player_render_work.move_accel[2] * (f32)player_render_work.fwd_ramp);
                if (move_flags & 0x20U) {
                    decay_ramp_toward_zero(&player_render_work.fwd_ramp);
                }
            } else {
                decay_ramp_toward_zero(&player_render_work.fwd_ramp);
                player_render_work.move_vel[2] =
                    player_render_work.move_accel[2] * (f32)player_render_work.fwd_ramp;
            }
        }
    } else {
        if ((move_flags & 1U) && (move_flags & 2U)) {
            player_render_work.move_vel[0] = local_move[0] * CORE_PI_HALF_SQRT2;
            player_render_work.move_vel[2] = local_move[2] * CORE_PI_HALF_SQRT2;
        } else {
            if (move_flags & 1U) {
                player_render_work.move_vel[0] = local_move[0];
            } else {
                decay_ramp_toward_zero(&player_render_work.strafe_ramp);
                player_render_work.move_vel[0] = 0.0f;
            }
            if (move_flags & 2U) {
                player_render_work.move_vel[2] = local_move[2];
                if (move_flags & 0x20U) {
                    decay_ramp_toward_zero(&player_render_work.fwd_ramp);
                }
            } else {
                decay_ramp_toward_zero(&player_render_work.fwd_ramp);
                player_render_work.move_vel[2] = 0.0f;
            }
        }
    }

    move_vec[0] = player_render_work.move_vel[0];
    move_vec[1] = 0.0f;
    move_vec[2] = player_render_work.move_vel[2];
    move_vec[3] = 1.0f;

    if (player_render_work.pad_mode != PAD_MODE_PRESSURE) {
        if (move_flags & 8U) {
            player_render_work.rot_vel[0] =
                rot_delta[0] + (player_render_work.rot_accel[0] * (f32)player_render_work.pitch_ramp);
            if (move_flags & 0x80U) {
                decay_ramp_toward_zero(&player_render_work.pitch_ramp);
            }
        } else {
            decay_ramp_toward_zero(&player_render_work.pitch_ramp);
            player_render_work.rot_vel[0] =
                player_render_work.rot_accel[0] * (f32)player_render_work.pitch_ramp;
        }
        if (move_flags & 4U) {
            player_render_work.rot_vel[1] =
                rot_delta[1] + (player_render_work.rot_accel[1] * (f32)player_render_work.yaw_ramp);
            if (move_flags & 0x40U) {
                decay_ramp_toward_zero(&player_render_work.yaw_ramp);
            }
        } else {
            decay_ramp_toward_zero(&player_render_work.yaw_ramp);
            player_render_work.rot_vel[1] =
                player_render_work.rot_accel[1] * (f32)player_render_work.yaw_ramp;
        }
    } else {
        if (move_flags & 8U) {
            player_render_work.rot_vel[0] = rot_delta[0];
        } else {
            player_render_work.rot_vel[0] = 0.0f;
        }
        decay_ramp_toward_zero(&player_render_work.pitch_ramp);

        if (move_flags & 4U) {
            player_render_work.rot_vel[1] = rot_delta[1];
            if (move_flags & 0x40U) {
                decay_ramp_toward_zero(&player_render_work.yaw_ramp);
            }
        } else {
            player_render_work.rot_vel[1] = 0.0f;
            decay_ramp_toward_zero(&player_render_work.yaw_ramp);
        }
    }
}

static void update_recoil_tap_state(void) {
    s32 held;

    if (player_render_work.recoil_flag_a == 0 || player_render_work.recoil_flag_b == 0) {
        held = (s32)pad_buttons_held.raw;
        if ((held & player_render_work.pitch_down_mask) &&
            (pad_buttons_pressed & player_render_work.pitch_down_mask)) {
            player_render_work.recoil_flag_a = 4;
        }
        if ((held & player_render_work.pitch_up_mask) &&
            (pad_buttons_pressed & player_render_work.pitch_up_mask)) {
            player_render_work.recoil_flag_b = 4;
        }
        if (player_render_work.recoil_flag_a != 0) {
            player_render_work.recoil_flag_a--;
        }
        if (player_render_work.recoil_flag_b != 0) {
            player_render_work.recoil_flag_b--;
            if (player_render_work.recoil_flag_b != 0 && player_render_work.recoil_flag_a != 0) {
                player_render_work.recoil_timer = 0;
            }
        }
    } else {
        core_w33_h_decay_camera_recoil();
    }
}

static u16 compute_support_ring_mask(const CorePlayerInputSpellEntry *spell_entry) {
    u16 elem_mask;
    s32 slot_idx;
    u8 sub_spell_idx;
    CorePlayerInputSpellEntry *sub_entry;

    elem_mask = 0U;
    for (slot_idx = 0; slot_idx < 5; slot_idx++) {
        sub_spell_idx = game_work_state.equipped_spells[5 + slot_idx];
        if (sub_spell_idx != 0U) {
            sub_entry = (CorePlayerInputSpellEntry *)(spell_entry_table + ((u32)sub_spell_idx << 8));
            elem_mask |= (u16)(spell_entry->flags & sub_entry->flags);
        }
    }
    return elem_mask;
}

static void update_spell_cast_and_cycle(s32 held_buttons) {
    CorePlayerInputSpellEntry *spell_entry;
    CorePlayerInputSpellDef *spell_def;
    CorePlayerInputSpawnedSpell *spawned;
    sceVu0FVECTOR spawn_rot;
    s32 active_count;
    s32 i;
    s32 tries;
    s32 mp_cost;
    u16 elem_mask;
    u8 spell_idx;
    u8 def_idx;

    active_count = 0;
    for (i = 0; i < 5; i++) {
        spell_idx = game_work_state.equipped_spells[i];
        spell_entry = (CorePlayerInputSpellEntry *)(spell_entry_table + ((u32)spell_idx << 8));
        if (spell_entry->def_idx != 0xFFU) {
            active_count++;
        }
    }
    if (active_count == 0) {
        return;
    }

    if (game_work_state.pad_mode_locked == 0 && (held_buttons & PAD_CIRCLE) && (pad_buttons_pressed & PAD_CIRCLE)) {
        for (tries = 0; tries < 5; tries++) {
            game_work_state.active_spell_slot = (u8)((game_work_state.active_spell_slot + 1U) % 5U);
            spell_idx = game_work_state.equipped_spells[game_work_state.active_spell_slot];
            spell_entry = (CorePlayerInputSpellEntry *)(spell_entry_table + ((u32)spell_idx << 8));
            if (spell_entry->def_idx != 0xFFU) {
                break;
            }
        }
        if (tries != 5) {
            item_hud_open_quick_item_bar();
        }
    }

    if (game_work_state.spell_charge_gauge < 0x64) {
        return;
    }
    if (!(held_buttons & PAD_SQUARE) || !(pad_buttons_pressed & PAD_SQUARE)) {
        return;
    }

    spell_idx = game_work_state.equipped_spells[game_work_state.active_spell_slot];
    spell_entry = (CorePlayerInputSpellEntry *)(spell_entry_table + ((u32)spell_idx << 8));
    def_idx = spell_entry->def_idx;
    if (def_idx == 0xFFU) {
        return;
    }

    spell_def = (CorePlayerInputSpellDef *)(spell_def_table + ((u32)def_idx << 6));
    mp_cost = spell_entry->mp_cost;
    if ((game_work_state.mode_flags & 2U) && (spell_entry->flags & 4U)) {
        mp_cost *= 2;
    }
    if (game_work_state.mode_flags & 0x10U) {
        mp_cost = (mp_cost * 7) / 10;
    }
    if (player_render_work.half_mp_flag != 0) {
        mp_cost /= 2;
    }

    if (game_work_state.cur_mp < mp_cost) {
        return;
    }

    if (spell_idx == 0x2FU) {
        game_loop_d_sync_actor_saved_camera();
    }

    if (spell_entry->has_tex_slots > 0) {
        for (i = 0; i < 8; i++) {
            if (spell_def->model_slot_ids[i] != 0U) {
                gfx_sync_model_tex_vram_bank(&entity_model_slots[spell_def->model_slot_ids[i]]);
            }
        }
        tex_ops_a_load_slot_buffers((s32)game_work_state.active_spell_slot);
    }

    if ((game_work_state.mode_flags & 2U) && (spell_entry->flags & 4U)) {
        for (i = 0; i < 2; i++) {
            Vector_Copy(spawn_rot, game_camera.rot);
            spawn_rot[1] = wrap_angle_pi((game_camera.rot[1] - 0.3f) + ((f32)i * 0.6f));
            elem_mask = compute_support_ring_mask(spell_entry);
            spawned = (CorePlayerInputSpawnedSpell *)effect_w29_b_spawn_spell(
                (s16)spell_def->spell_id, game_camera.pos, spawn_rot,
                (s32)(uintptr_t)spell_entry->payload, ((u32)elem_mask << 16) | 0x100U);
            spawned->spell_def = spell_def;
        }
    } else {
        elem_mask = compute_support_ring_mask(spell_entry);
        spawned = (CorePlayerInputSpawnedSpell *)effect_w29_b_spawn_spell(
            (s16)spell_def->spell_id, game_camera.pos, game_camera.rot,
            (s32)(uintptr_t)spell_entry->payload, ((u32)elem_mask << 16) | 0x100U);
        spawned->spell_def = spell_def;
    }

    game_work_state.spell_charge_gauge = 0;
    game_work_state.cur_mp -= (s16)mp_cost;
    game_work_state.spell_cooldown = spell_entry->cooldown;
}

static void update_weapon_swing_input(s32 held_buttons) {
    s32 i;

    if (player_render_work.weapon_swing_state == 0U &&
        (held_buttons & PAD_TRIANGLE) && (pad_buttons_pressed & PAD_TRIANGLE)) {
        sound_ops_a_play_se_simple((s32)player_render_work.weapon_data[1] + 0x64, 0x3C007F);
        for (i = 0x1F; i >= 0; i--) {
            player_render_work.weapon_hit_flags[i] = 0U;
        }
        player_render_work.weapon_swing_state = (game_work_state.mode_flags & 1U) ? 4U : 1U;
        tex_ops_a_select_anim_slot((s32)(uintptr_t)&stage_model_work, 0);
        gfx_find_nth_bone_marker_pos(&stage_model_work,
                                     (s32)player_render_work.weapon_data[3],
                                     player_weapon_hit_verts[0], 0);
        gfx_find_nth_bone_marker_pos(&stage_model_work,
                                     (s32)player_render_work.weapon_data[3],
                                     player_weapon_hit_verts[1], 1);
    }

    if (player_render_work.weapon_swing_state != 0U) {
        core_update_player_weapon_swing();
    }
}
