/* Scripted camera look/turn, extra model binding, sync wait, and model rotation opcodes. */
#include "common.h"
#include "save/save_cam_model_ops.h"

static f32 save_absf(f32 value) {
    if (!(value > 0.0f)) {
        return -value;
    }
    return value;
}

static void save_stop_camera_look(SaveCamOpCmd *cmd) {
    player_render_work.cam_mode_flag = 0;
    player_render_work.cam_active = 0;
    player_render_work.cam_look_active = 0;
    player_render_work.cam_pitch_flag = 0;
    cmd->active = 0;
}

static void save_ensure_slot_radians(SaveCamOpCmd *cmd, s32 slot_idx) {
    if (!(cmd->step & 1)) {
        cmd->slots[slot_idx].value.as_f32 = save_ui_a_deg_to_rad(cmd->slots[slot_idx].value.as_f32);
        cmd->step |= 1;
    }
}

static void save_step_model_rot_axis(
    SaveCamOpCmd *cmd,
    SaveCamModelSlot *model,
    s32 axis,
    s32 delta_slot,
    s32 frames_slot) {
    f32 angle = model->rot[axis] + cmd->slots[delta_slot].value.as_f32;
    f32 wrap_offset = -6.2831854820251465f;

    if (!(3.1415927410125732f < angle)) {
        wrap_offset = 0.0f;
        if (angle < -3.1415927410125732f) {
            wrap_offset = 6.2831854820251465f;
        }
    }
    model->rot[axis] = angle + wrap_offset;
    cmd->slots[frames_slot].value.as_s32 -= 1;
    if (cmd->slots[frames_slot].value.as_s32 == 0) {
        cmd->active = 0;
    }
}

void save_op_set_camera_look_target(SaveCamOpCmd *cmd) {
    f32 turn_speed = cmd->slots[3].value.as_f32;

    player_render_work.cam_look_active = 1;
    player_render_work.cam_look_pos[0] = cmd->slots[0].value.as_f32;
    player_render_work.cam_turn_accel_steps = cmd->slots[5].value.as_s32;
    player_render_work.cam_look_pos[1] = cmd->slots[1].value.as_f32;
    player_render_work.cam_look_pos[3] = 1.0f;
    player_render_work.cam_look_pos[2] = cmd->slots[2].value.as_f32;
    player_render_work.cam_turn_max_speed = turn_speed;
    player_render_work.cam_turn_speed = turn_speed;
    player_render_work.cam_pitch_flag = 0;
    player_render_work.cam_turn_accel = cmd->slots[4].value.as_f32;
    cmd->active = 0;
}

void save_op_bind_extra_model_cam(SaveCamOpCmd *cmd) {
    s32 slot_index = cmd->slots[0].value.as_s32;

    player_render_work.extra_model_slot = script_extra_model_slots + (slot_index * 0x180);
    player_render_work.extra_model_mode = 0xFF;
    game_work_state.cam_anchor_flag_b = 2;
    player_render_work.extra_model_index = (u8)slot_index;
    game_work_state.clock_pause_b = 1;
    cmd->active = 0;
}

void save_op_wait_sync_mode_a(SaveCamOpCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.script_sync_flag = 0xA;
        cmd->step = 0xA;
    }
    if (game_work_state.script_sync_flag == 0) {
        cmd->active = 0;
    }
}

void save_op_turn_camera_to_pos(SaveCamOpCmd *cmd) {
    f32 target_yaw;
    f32 pitch_diff;
    f32 yaw_diff_raw;
    f32 abs_yaw_diff;
    f32 wrapped_yaw_diff;
    f32 turn_accel;
    s32 accel_steps;
    f32 rot_delta_x;
    f32 rot_delta_y;

    if (cmd->step == 0) {
        turn_accel = cmd->slots[3].value.as_f32 * 0.01745329238474369f;
        player_render_work.cam_mode_flag = 2;
        player_render_work.cam_look_active = 1;
        player_render_work.cam_active = 1;
        player_render_work.cam_pitch_flag = 1;
        player_render_work.cam_target_pos[0] = game_camera.pos[0];
        player_render_work.cam_target_pos[1] = game_camera.pos[1];
        player_render_work.cam_target_pos[2] = game_camera.pos[2];
        player_render_work.cam_move_speed = 0.1f;
        player_render_work.cam_look_pos[0] = cmd->slots[0].value.as_f32;
        player_render_work.cam_turn_accel_steps = cmd->slots[4].value.as_s32;
        player_render_work.cam_look_pos[1] = cmd->slots[1].value.as_f32;
        player_render_work.cam_look_pos[3] = 1.0f;
        player_render_work.cam_look_pos[2] = cmd->slots[2].value.as_f32;
        player_render_work.cam_turn_max_speed = 0.0f;
        player_render_work.cam_turn_speed = 0.0f;
        cmd->slots[3].value.as_f32 = turn_accel;
        player_render_work.cam_mode_flag = 4;
        player_render_work.cam_turn_accel = turn_accel;
        cmd->prev_cam_rot[0] = game_camera.rot[0];
        cmd->step += 1;
        cmd->prev_cam_rot[1] = game_camera.rot[1];
        return;
    }

    target_yaw = Vec_AngleXZ(game_camera.pos, player_cam_look_pos);
    pitch_diff = save_absf(Vec_AnglePitch(game_camera.pos, player_cam_look_pos) - game_camera.rot[0]);
    yaw_diff_raw = target_yaw - game_camera.rot[1];
    abs_yaw_diff = save_absf(yaw_diff_raw);
    if (3.1415927410125732f <= abs_yaw_diff) {
        if (yaw_diff_raw < save_cam_neg_zero) {
            wrapped_yaw_diff = yaw_diff_raw + 6.2831854820251465f;
        } else {
            wrapped_yaw_diff = 6.2831854820251465f - yaw_diff_raw;
        }
    } else {
        wrapped_yaw_diff = abs_yaw_diff;
    }

    accel_steps = player_render_work.cam_turn_accel_steps;
    turn_accel = player_render_work.cam_turn_accel;
    if ((wrapped_yaw_diff < (turn_accel * (f32)(((accel_steps * accel_steps) + accel_steps) / 2))) &&
        (turn_accel < player_render_work.cam_turn_speed)) {
        player_render_work.cam_turn_speed -= turn_accel;
    }
    if (player_render_work.cam_turn_accel_steps >= cmd->step) {
        player_render_work.cam_turn_speed += player_render_work.cam_turn_accel;
    }
    if (player_render_work.cam_turn_speed < player_render_work.cam_turn_max_speed) {
        player_render_work.cam_turn_speed = player_render_work.cam_turn_max_speed;
    }
    cmd->step += 1;
    cmd->prev_cam_rot[0] = wrapped_yaw_diff;

    if (abs_yaw_diff < 0.02f) {
        if (pitch_diff < 0.02f) {
            player_render_work.cam_pitch_flag = 0;
            player_render_work.cam_active = 0;
            player_render_work.cam_look_active = 0;
            cmd->active = 0;
        }
    } else if ((6.26f < abs_yaw_diff) && (pitch_diff < 0.02f)) {
        save_stop_camera_look(cmd);
    }

    if (wrapped_yaw_diff < 0.02f) {
        cmd->settle_timer += 1;
        if (cmd->settle_timer >= 0x12D) {
            save_stop_camera_look(cmd);
        }
    }

    rot_delta_x = save_absf(cmd->prev_cam_rot[0] - game_camera.rot[0]);
    rot_delta_y = save_absf(cmd->prev_cam_rot[1] - game_camera.rot[1]);
    if ((rot_delta_x < 0.02f) || (6.26f < rot_delta_x)) {
        cmd->stall_timer += 1;
    }
    if ((rot_delta_y < 0.02f) || (6.26f < rot_delta_y)) {
        cmd->stall_timer += 1;
    }
    if (cmd->stall_timer >= 0x258) {
        save_stop_camera_look(cmd);
    }

    cmd->elapsed_frames += 1;
    if (cmd->elapsed_frames >= 0x960) {
        save_stop_camera_look(cmd);
    }
    cmd->prev_cam_rot[0] = game_camera.rot[0];
    cmd->prev_cam_rot[1] = game_camera.rot[1];
}

void save_op_rotate_prop_x(SaveCamOpCmd *cmd) {
    SaveCamModelSlot *prop;

    save_ensure_slot_radians(cmd, 1);
    prop = (SaveCamModelSlot *)(s64)stage_prop_model_slots + cmd->slots[0].value.as_s32;
    save_step_model_rot_axis(cmd, prop, 0, 1, 2);
}

void save_op_rotate_prop_y(SaveCamOpCmd *cmd) {
    SaveCamModelSlot *prop;

    save_ensure_slot_radians(cmd, 1);
    prop = (SaveCamModelSlot *)(s64)stage_prop_model_slots + cmd->slots[0].value.as_s32;
    save_step_model_rot_axis(cmd, prop, 1, 1, 2);
}

void save_op_rotate_prop_z(SaveCamOpCmd *cmd) {
    SaveCamModelSlot *prop;

    save_ensure_slot_radians(cmd, 1);
    prop = (SaveCamModelSlot *)(s64)stage_prop_model_slots + cmd->slots[0].value.as_s32;
    save_step_model_rot_axis(cmd, prop, 2, 1, 2);
}

void save_op_rotate_entity_x(SaveCamOpCmd *cmd) {
    SaveCamModelSlot *entity;

    save_ensure_slot_radians(cmd, 2);
    entity = (SaveCamModelSlot *)(s64)script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    save_step_model_rot_axis(cmd, entity, 0, 2, 3);
}
