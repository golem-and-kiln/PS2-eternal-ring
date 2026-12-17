/* Script-driven screen fade-in/fade-out and camera interpolation opcodes. */
#include "common.h"
#include "script/script_camera_fade.h"

void script_op_fade_in(ScriptCamOpContext *cmd) {
    if (cmd->step == 0) {
        game_work_state.fade_mode = 2;
        game_work_state.fade_alpha = 0;
        game_work_state.fade_speed = cmd->slots[0].value.as_u8;
        cmd->step = 1;
    }
    if (game_work_state.fade_alpha >= 0xFF) {
        cmd->active = 0;
    }
}

void script_op_fade_out(ScriptCamOpContext *cmd) {
    if (cmd->step == 0) {
        game_work_state.fade_mode = 1;
        game_work_state.fade_alpha = 0;
        game_work_state.fade_speed = cmd->slots[0].value.as_u8;
        cmd->step = 1;
    }
    if (game_work_state.fade_alpha >= 0xFF) {
        cmd->active = 0;
    }
}

void script_op_move_camera(ScriptCamOpContext *cmd) {
    f32 delta_x;
    f32 delta_z;
    f32 dist_xz;
    f32 move_accel;
    s32 accel_steps;
    f32 target_yaw;
    f32 pitch_diff;
    f32 yaw_diff_raw;
    f32 abs_yaw_diff;
    f32 wrapped_yaw_diff;
    f32 turn_accel;
    s32 turn_accel_steps;

    if (cmd->step == 0) {
        player_render_work.cam_active = 1;
        player_render_work.cam_target_pos[0] = cmd->slots[0].value.as_f32;
        player_render_work.cam_target_pos[1] = cmd->slots[1].value.as_f32;
        player_render_work.cam_target_pos[2] = cmd->slots[2].value.as_f32;
        player_render_work.cam_move_speed = cmd->slots[3].value.as_f32;
        if (player_render_work.cam_look_active == 0) {
            player_render_work.cam_turn_speed = cmd->slots[6].value.as_f32;
            player_render_work.cam_turn_accel_steps = cmd->slots[8].value.as_s32;
            player_render_work.cam_turn_max_speed = cmd->slots[6].value.as_f32;
            player_render_work.cam_turn_accel = cmd->slots[7].value.as_f32;
        }
        player_render_work.cam_pitch_flag = 0;
        player_render_work.cam_mode_flag = cmd->slots[9].value.as_u8;
        cmd->step += 1;
        return;
    }

    delta_x = game_camera.pos[0] - cmd->prev_cam_pos[0];
    if (!(delta_x > 0.0f)) {
        delta_x = -delta_x;
    }
    delta_z = game_camera.pos[2] - cmd->prev_cam_pos[2];
    if (!(delta_z > 0.0f)) {
        delta_z = -delta_z;
    }
    if ((delta_x < 2.0f) || (delta_z < 2.0f)) {
        cmd->stall_timer += 1;
    }
    if (cmd->stall_timer >= 0x259) {
        player_render_work.cam_look_active = 0;
        player_render_work.cam_active = 0;
        cmd->active = 0;
    }

    dist_xz = Vec_DistanceXZ(game_camera.pos, player_cam_target_pos);
    accel_steps = cmd->slots[5].value.as_s32;
    move_accel = cmd->slots[4].value.as_f32;
    if (dist_xz < (move_accel * (f32)(((accel_steps * accel_steps) + accel_steps) / 2))) {
        if (move_accel < player_render_work.cam_move_speed) {
            player_render_work.cam_move_speed -= move_accel;
        }
    }
    if (cmd->slots[5].value.as_s32 >= cmd->step) {
        player_render_work.cam_move_speed += cmd->slots[4].value.as_f32;
    }
    if (player_render_work.cam_move_speed < cmd->slots[3].value.as_f32) {
        player_render_work.cam_move_speed = cmd->slots[3].value.as_f32;
    }

    pitch_diff = 0.0f;
    if (player_render_work.cam_look_active != 0) {
        target_yaw = Vec_AngleXZ(game_camera.pos, player_render_work.cam_look_pos);
        pitch_diff = Vec_AnglePitch(game_camera.pos, player_render_work.cam_look_pos) - game_camera.rot[0];
        if (!(pitch_diff > 0.0f)) {
            pitch_diff = -pitch_diff;
        }
    } else {
        target_yaw = Vec_AngleXZ(game_camera.pos, player_render_work.cam_target_pos);
    }

    yaw_diff_raw = target_yaw - game_camera.rot[1];
    abs_yaw_diff = yaw_diff_raw;
    if (!(abs_yaw_diff > 0.0f)) {
        abs_yaw_diff = -abs_yaw_diff;
    }
    if (3.1415927410125732f <= abs_yaw_diff) {
        if (yaw_diff_raw < script_cam_neg_zero) {
            wrapped_yaw_diff = yaw_diff_raw + 6.2831854820251465f;
        } else {
            wrapped_yaw_diff = 6.2831854820251465f - yaw_diff_raw;
        }
    } else {
        wrapped_yaw_diff = abs_yaw_diff;
    }

    turn_accel_steps = player_render_work.cam_turn_accel_steps;
    turn_accel = player_render_work.cam_turn_accel;
    if (wrapped_yaw_diff < (turn_accel * (f32)(((turn_accel_steps * turn_accel_steps) + turn_accel_steps) / 2))) {
        if (turn_accel < player_render_work.cam_turn_speed) {
            player_render_work.cam_turn_speed -= turn_accel;
        }
    }
    if (player_render_work.cam_turn_accel_steps >= cmd->step) {
        player_render_work.cam_turn_speed += player_render_work.cam_turn_accel;
    }
    if (player_render_work.cam_turn_speed < player_render_work.cam_turn_max_speed) {
        player_render_work.cam_turn_speed = player_render_work.cam_turn_max_speed;
    }

    cmd->step += 1;
    if (dist_xz < 1.0f) {
        if ((player_render_work.cam_look_active == 0) ||
            (((abs_yaw_diff < 0.01f) || (6.283f < abs_yaw_diff)) && (pitch_diff < 0.02f))) {
            player_render_work.cam_look_active = 0;
            player_render_work.cam_active = 0;
            cmd->active = 0;
        }
    }

    cmd->prev_cam_pos[0] = game_camera.pos[0];
    cmd->prev_cam_pos[1] = game_camera.pos[1];
    cmd->prev_cam_pos[2] = game_camera.pos[2];
}
