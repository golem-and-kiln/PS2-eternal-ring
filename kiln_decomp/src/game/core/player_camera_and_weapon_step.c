/* Camera angle stepping, debug free-fly camera, player step/bob, and weapon swing update. */
#include "common.h"
#include "core/player_camera_and_weapon_step.h"
#include <libgraph.h>
#include <stdint.h>

static f32 clamp_angle_step(f32 diff, f32 max_step, f32 zero_threshold);
static void step_ramp_clamped(s32 *ramp, s32 delta, s32 min_val, s32 max_val);
static void decay_ramp_toward_zero(s32 *ramp);
static f32 wrap_angle_pi(f32 angle);

f32 core_step_angle_yaw_towards(f32 *src_pos, f32 *dst_pos, f32 current_yaw, f32 max_step) {
    f32 diff;

    diff = Vec_AngleXZ(src_pos, dst_pos) - current_yaw;
    return clamp_angle_step(diff, max_step, camera_yaw_zero_threshold);
}

f32 core_step_angle_pitch_towards(f32 *src_pos, f32 *dst_pos, f32 current_pitch, f32 max_step) {
    f32 diff;

    diff = Vec_AnglePitch(src_pos, dst_pos) - current_pitch;
    return clamp_angle_step(diff, max_step, camera_pitch_zero_threshold);
}

void core_update_debug_free_camera(void) {
    sceVu0FVECTOR world_move;
    sceVu0FVECTOR local_move = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0FVECTOR move_vec = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0FVECTOR pull_vec;
    sceVu0FVECTOR neg_cam_pos;
    sceVu0FMATRIX rot_mat;
    f32 rot_delta[2] = {0.0f, 0.0f};
    f32 yaw_pi;
    f32 neg_pitch;
    f32 dist_xz;
    s32 held_buttons;

    player_render_work.move_accel[0] = 0.2f;
    player_render_work.move_accel[2] = 0.2f;
    player_render_work.rot_accel[0] = 0.0006f;
    player_render_work.rot_accel[1] = 0.0008f;
    player_render_work.move_flags = 0U;

    held_buttons = (s32)pad_buttons_held.raw;
    if (held_buttons & PAD_R2) {
        step_ramp_clamped(&player_render_work.pitch_ramp, -1, -25, 25);
        player_render_work.move_flags |= 0x08U;
        rot_delta[0] = -0.006f;
    }
    if (held_buttons & PAD_L2) {
        step_ramp_clamped(&player_render_work.pitch_ramp, 1, -25, 25);
        player_render_work.move_flags |= 0x08U;
        rot_delta[0] = 0.006f;
    }
    if (held_buttons & PAD_RIGHT) {
        step_ramp_clamped(&player_render_work.yaw_ramp, 1, -25, 25);
        player_render_work.move_flags |= 0x04U;
        rot_delta[1] = 0.006f;
    }
    if (held_buttons & PAD_LEFT) {
        step_ramp_clamped(&player_render_work.yaw_ramp, -1, -25, 25);
        player_render_work.move_flags |= 0x04U;
        rot_delta[1] = -0.006f;
    }
    if (held_buttons & PAD_R1) {
        step_ramp_clamped(&player_render_work.strafe_ramp, 1, -20, 20);
        player_render_work.move_flags |= 0x01U;
        move_vec[0] = 1.5f;
    }
    if (held_buttons & PAD_L1) {
        step_ramp_clamped(&player_render_work.strafe_ramp, -1, -20, 20);
        player_render_work.move_flags |= 0x01U;
        move_vec[0] = -1.5f;
    }
    if (held_buttons & PAD_UP) {
        step_ramp_clamped(&player_render_work.fwd_ramp, 1, -20, 20);
        player_render_work.move_flags |= 0x02U;
        move_vec[2] = 1.5f;
    }
    if (held_buttons & PAD_DOWN) {
        step_ramp_clamped(&player_render_work.fwd_ramp, -1, -20, 20);
        player_render_work.move_flags |= 0x02U;
        move_vec[2] = -1.5f;
    }

    move_vec[1] = 0.0f;
    move_vec[3] = 1.0f;
    if (held_buttons & PAD_TRIANGLE) {
        move_vec[1] = -5.0f;
    }
    if (held_buttons & PAD_CROSS) {
        move_vec[1] += 5.0f;
    }

    if ((player_render_work.move_flags & 0x01U) && (player_render_work.move_flags & 0x02U)) {
        player_render_work.move_vel[0] =
            (move_vec[0] + (player_render_work.move_accel[0] * (f32)player_render_work.strafe_ramp)) *
            CORE_CAM_DIAG_INV_SQRT2;
        player_render_work.move_vel[2] =
            (move_vec[2] + (player_render_work.move_accel[2] * (f32)player_render_work.fwd_ramp)) *
            CORE_CAM_DIAG_INV_SQRT2;
    } else {
        if (player_render_work.move_flags & 0x01U) {
            player_render_work.move_vel[0] =
                move_vec[0] + (player_render_work.move_accel[0] * (f32)player_render_work.strafe_ramp);
        } else {
            decay_ramp_toward_zero(&player_render_work.strafe_ramp);
            player_render_work.move_vel[0] =
                player_render_work.move_accel[0] * (f32)player_render_work.strafe_ramp;
        }
        if (player_render_work.move_flags & 0x02U) {
            player_render_work.move_vel[2] =
                move_vec[2] + (player_render_work.move_accel[2] * (f32)player_render_work.fwd_ramp);
            if (player_render_work.move_flags & 0x20U) {
                decay_ramp_toward_zero(&player_render_work.fwd_ramp);
            }
        } else {
            decay_ramp_toward_zero(&player_render_work.fwd_ramp);
            player_render_work.move_vel[2] =
                player_render_work.move_accel[2] * (f32)player_render_work.fwd_ramp;
        }
    }

    move_vec[0] = player_render_work.move_vel[0];
    move_vec[2] = player_render_work.move_vel[2];

    if (player_render_work.move_flags & 0x08U) {
        player_render_work.rot_vel[0] =
            rot_delta[0] + (player_render_work.rot_accel[0] * (f32)player_render_work.pitch_ramp);
    } else {
        decay_ramp_toward_zero(&player_render_work.pitch_ramp);
        player_render_work.rot_vel[0] =
            player_render_work.rot_accel[0] * (f32)player_render_work.pitch_ramp;
    }

    if (player_render_work.move_flags & 0x04U) {
        player_render_work.rot_vel[1] =
            rot_delta[1] + (player_render_work.rot_accel[1] * (f32)player_render_work.yaw_ramp);
        if (player_render_work.move_flags & 0x40U) {
            decay_ramp_toward_zero(&player_render_work.yaw_ramp);
        }
    } else {
        decay_ramp_toward_zero(&player_render_work.yaw_ramp);
        player_render_work.rot_vel[1] =
            player_render_work.rot_accel[1] * (f32)player_render_work.yaw_ramp;
    }

    if (script_cam_rot_lock[0] == 0U) {
        game_camera.rot[0] += player_render_work.rot_vel[0];
        game_camera.rot[1] += player_render_work.rot_vel[1];
    }

    if (held_buttons & PAD_CIRCLE) {
        Vector_Scale(move_vec, move_vec, 8.0f);
    }

    game_camera.rot[0] = wrap_angle_pi(game_camera.rot[0]);
    game_camera.rot[1] = wrap_angle_pi(game_camera.rot[1]);
    yaw_pi = wrap_angle_pi(CORE_CAM_PI_VALUE - game_camera.rot[1]);
    neg_pitch = -game_camera.rot[0];

    sceVu0RotMatrixY(rot_mat, identity_matrix, -yaw_pi);
    Vector_ApplyMatrix(local_move, (f32 *)rot_mat, move_vec);

    if ((player_render_work.cam_active != 0U) && (player_render_work.cam_mode_flag & 0x02U)) {
        player_render_work.move_flags |= 0x22U;
        Vector_Subtract(pull_vec, game_camera.pos, player_render_work.cam_target_pos);
        pull_vec[1] = 0.0f;
        sceVu0Normalize(pull_vec, pull_vec);
        dist_xz = Vec_DistanceXZ(game_camera.pos, player_render_work.cam_target_pos);
        Vector_Scale(pull_vec, pull_vec,
                     (dist_xz < player_render_work.cam_move_speed) ? dist_xz : player_render_work.cam_move_speed);
        local_move[0] -= pull_vec[0];
        local_move[2] -= pull_vec[2];
    }

    player_render_work.eye_height_offset += local_move[1];
    Vector_Add(game_camera.pos, game_camera.pos, local_move);
    game_camera.pos[1] = (player_render_work.eye_height_offset - player_render_work.height) -
                         player_render_work.eye_drop_offset;

    sceVu0RotMatrixY(view_proj_matrix_a, identity_matrix, yaw_pi);
    sceVu0RotMatrixX(view_proj_matrix_a, view_proj_matrix_a, neg_pitch);
    sceVu0RotMatrixZ(view_proj_matrix_a, view_proj_matrix_a, game_camera.rot[2]);
    sceVu0InversMatrix(player_render_work.camera_matrix, view_proj_matrix_a);

    neg_cam_pos[0] = -game_camera.pos[0];
    neg_cam_pos[1] = -game_camera.pos[1];
    neg_cam_pos[2] = -game_camera.pos[2];
    neg_cam_pos[3] = 1.0f;
    Vector_ApplyMatrix(world_move, (f32 *)view_proj_matrix_a, neg_cam_pos);
    sceVu0TransMatrix(view_proj_matrix_a, view_proj_matrix_a, world_move);
    sceVu0MulMatrix(world_view_matrix, screen_view_matrix, view_proj_matrix_a);
}

void core_step_player_surface_fx(void) {
    s32 bob_offset;

    if ((player_render_work.head_bob_phase == 0x27) && (game_work_state.mode_flags & 0x800U)) {
        if (game_work_state.exp_step_counter == 0) {
            game_work_state.exp_step_counter = 4;
        } else {
            game_work_state.exp_step_counter--;
            if ((game_work_state.exp_step_counter == 0) && (player_render_work.cam_active == 0U)) {
                libdev_add_player_exp(1, 1);
            }
        }
    }

    if (player_render_work.head_bob_locked == 1U) {
        return;
    }

    if (player_render_work.move_flags & 0x07U) {
        player_render_work.head_bob_phase = (s16)((player_render_work.head_bob_phase + 1) % 40);
    } else if (player_render_work.head_bob_phase != 0) {
        if (player_render_work.head_bob_phase >= 10) {
            player_render_work.head_bob_phase = (s16)((player_render_work.head_bob_phase + 1) % 40);
        } else {
            player_render_work.head_bob_phase--;
        }
    }

    if (head_bob_enabled != 0) {
        bob_offset = ((s32)player_render_work.head_bob_phase % 40) - 20;
        if (bob_offset < 0) {
            bob_offset = -bob_offset;
        }
        player_render_work.eye_drop_offset = 8.0f - (((f32)bob_offset * 8.0f) / 20.0f);
    }
}

void core_step_player_up(void) {
    f32 step_amount;
    f32 next_height;
    f32 bounce_height;
    s32 fall_excess;
    s32 timer_val;

    player_render_work.step_up_active = 1U;
    if (player_render_work.eye_height_offset < player_render_work.target_floor_y) {
        timer_val = (s32)player_render_work.step_up_timer;
        step_amount = (f32)(timer_val * timer_val) * 0.125f;
        if (step_amount < 5.0f) {
            step_amount = 5.0f;
        }
        if (step_amount > 60.0f) {
            step_amount = 60.0f;
        }

        next_height = player_render_work.eye_height_offset + step_amount;
        if ((player_render_work.target_floor_y - next_height) >= 0.0002f) {
            player_render_work.eye_height_offset = next_height;
        } else {
            if (timer_val >= 0x11) {
                if (timer_val >= 0x16) {
                    sound_ops_a_play_se_simple(0x15, 0x3C007F);
                } else {
                    sound_ops_a_play_se_simple(0x13, 0x3C007F);
                }
            }

            if (timer_val < 0x16) {
                player_render_work.eye_height_offset = player_render_work.target_floor_y;
            } else {
                bounce_height = (timer_val < 0x29) ? (f32)timer_val : 40.0f;
                player_render_work.eye_height_offset = player_render_work.target_floor_y + bounce_height;
                fall_excess = timer_val - 0x10;
                if (fall_excess > 0) {
                    game_work_state.hazard_saved_hp += (u16)((fall_excess * fall_excess) / 16);
                }
            }

            player_render_work.step_up_timer = 0;
            player_render_work.step_up_active = 0U;
        }
    }

    player_render_work.step_up_timer++;
}

void core_step_player_down(void) {
    f32 step_amount;
    f32 next_height;
    s32 timer_val;

    player_render_work.step_down_active = 1U;
    if (player_render_work.target_floor_y < player_render_work.eye_height_offset) {
        timer_val = (s32)player_render_work.step_down_timer;
        step_amount = ((f32)(timer_val * timer_val) * 0.125f) + 1.0f;
        if (step_amount < 6.0f) {
            step_amount = 6.0f;
        }
        if (step_amount > 32.0f) {
            step_amount = 32.0f;
        }

        next_height = player_render_work.eye_height_offset - step_amount;
        if ((next_height - player_render_work.target_floor_y) >= 0.0002f) {
            player_render_work.eye_height_offset = next_height;
        } else {
            player_render_work.eye_height_offset = player_render_work.target_floor_y;
        }
    }

    player_render_work.step_down_timer++;
}

void core_update_player_weapon_swing(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX view_mat_biased;
    sceVu0FMATRIX color_mat;
    u16 part_count;
    s32 sub_step;
    s32 part_idx;
    u16 frame_idx;
    s32 vert_pair_idx;
    s32 hit_idx;

    part_count = stage_model_work.part_count;
    sub_step = (game_work_state.mode_flags & 0x01U) ? 3 : 0;

    while (sub_step >= 0) {
        gfx_update_model_anim(&stage_model_work);
        ModelXform_BuildInstanceMatrix(&stage_model_work);

        for (part_idx = 0; part_idx < (s32)part_count; part_idx++) {
            ModelXform_BuildPartMatrix(&stage_model_work, &stage_model_work.part_nodes[part_idx],
                                       stage_model_work.part_nodes[part_idx].mat);
        }
        for (part_idx = 0; part_idx < (s32)part_count; part_idx++) {
            core_propagate_part_matrix(&stage_model_work.part_nodes[part_idx]);
        }
        for (part_idx = 0; part_idx < (s32)part_count; part_idx++) {
            Matrix_Multiply(stage_model_work.part_nodes[part_idx].mat, stage_model_work.world_mat,
                            stage_model_work.part_nodes[part_idx].mat);
        }

        LightMatrix_BuildScaled(&stage_model_work, light_mat, color_mat);
        gfx_bind_omd_part_matrices(&stage_model_work);

        frame_idx = stage_model_work.anim->frame_idx;
        vert_pair_idx = (s32)frame_idx * 2;
        gfx_find_nth_bone_marker_pos(&stage_model_work, (s32)player_render_work.attack_data->bone_id,
                                     player_weapon_hit_verts[vert_pair_idx], 0);
        gfx_find_nth_bone_marker_pos(&stage_model_work, (s32)player_render_work.attack_data->bone_id,
                                     player_weapon_hit_verts[vert_pair_idx + 1], 1);

        if (sub_step == 0) {
            sceVu0CopyMatrix(view_mat_biased, world_view_matrix);
            view_mat_biased[3][2] += 2000000.0f;
            sceGsSyncPath(0, 0);
            game_loop_a_send_vif1_light_packet(stage_model_work.omd_packet_end, &view_mat_biased, light_mat, color_mat);

            if ((game_work_state.mode_flags & 0x04U) &&
                ((s32)player_render_work.attack_data->swing_start_frame < (s32)frame_idx) &&
                ((s32)frame_idx < (s32)player_render_work.attack_data->swing_end_frame)) {
                effect_particle_extra.pos_a[0] = player_weapon_hit_verts[vert_pair_idx][0];
                effect_particle_extra.pos_a[1] = player_weapon_hit_verts[vert_pair_idx][1];
                effect_particle_extra.pos_a[2] = player_weapon_hit_verts[vert_pair_idx][2];
                effect_particle_extra.pos_b[0] = player_weapon_hit_verts[vert_pair_idx + 1][0];
                effect_particle_extra.pos_b[1] = player_weapon_hit_verts[vert_pair_idx + 1][1];
                effect_particle_extra.pos_b[2] = player_weapon_hit_verts[vert_pair_idx + 1][2];
                effect_w29_b_spawn_spell(9, game_camera.pos, game_camera.rot,
                                         (s32)(uintptr_t)game_work_state.spell_power_buf, 0x100U);
            }
        }

        if (tex_ops_c_is_anim_finished(&stage_model_work) != 0) {
            player_render_work.weapon_swing_state--;
            for (hit_idx = 0x1F; hit_idx >= 0; hit_idx--) {
                player_render_work.weapon_hit_flags[hit_idx] = 0U;
            }
        }

        if (((s32)player_render_work.attack_data->swing_start_frame < (s32)frame_idx) &&
            ((s32)frame_idx < (s32)player_render_work.attack_data->swing_end_frame)) {
            core_check_player_sword_hits(&stage_model_work, 3);
        }

        sub_step--;
    }
}

static f32 clamp_angle_step(f32 diff, f32 max_step, f32 zero_threshold) {
    f32 abs_diff;
    f32 wrapped_diff;

    abs_diff = (diff > 0.0f) ? diff : -diff;
    if (abs_diff < max_step) {
        return diff;
    }

    if (abs_diff < CORE_CAM_PI_VALUE) {
        return (diff < zero_threshold) ? -max_step : max_step;
    }

    if (diff < zero_threshold) {
        wrapped_diff = diff + CORE_CAM_TWO_PI_VALUE;
        return (wrapped_diff < max_step) ? wrapped_diff : max_step;
    }

    wrapped_diff = CORE_CAM_TWO_PI_VALUE - diff;
    return (wrapped_diff < max_step) ? -wrapped_diff : -max_step;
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

static f32 wrap_angle_pi(f32 angle) {
    if (angle > CORE_CAM_PI_VALUE) {
        angle -= CORE_CAM_TWO_PI_VALUE;
    }
    if (angle < -CORE_CAM_PI_VALUE) {
        angle += CORE_CAM_TWO_PI_VALUE;
    }
    return angle;
}
