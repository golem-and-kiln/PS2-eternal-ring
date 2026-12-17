/* Scripted entity Y/Z rotation, particle spawning/configuration, and smooth camera aiming opcodes. */
#include "common.h"
#include "save/save_particle_cam_ops.h"
#include <math.h>

static f32 save_wrap_angle_rad(f32 angle) {
    if (3.1415927410125732f < angle) {
        return angle - 6.2831854820251465f;
    }
    if (angle < -3.1415927410125732f) {
        return angle + 6.2831854820251465f;
    }
    return angle;
}

static void save_step_entity_rot_axis(SaveParticleCamCmd *cmd, s32 axis) {
    SaveTargetEntityPose *entity;
    f32 wrapped_angle;

    if (!(cmd->state_flags & 1)) {
        cmd->slots[2].value.as_f32 = save_ui_a_deg_to_rad(cmd->slots[2].value.as_f32);
        cmd->state_flags |= 1;
    }
    entity = (SaveTargetEntityPose *)(s64)script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    wrapped_angle = save_wrap_angle_rad(entity->rot[axis] + cmd->slots[2].value.as_f32);
    entity->rot[axis] = wrapped_angle;
    cmd->slots[3].value.as_s32 -= 1;
    if (cmd->slots[3].value.as_s32 == 0) {
        cmd->active = 0;
    }
}

void save_op_rotate_entity_y(SaveParticleCamCmd *cmd) {
    save_step_entity_rot_axis(cmd, 1);
}

void save_op_rotate_entity_z(SaveParticleCamCmd *cmd) {
    save_step_entity_rot_axis(cmd, 2);
}

void save_op_spawn_particle(SaveParticleCamCmd *cmd) {
    f32 pos[4];
    f32 vel[4];
    f32 scale[4];
    f32 color[4];

    pos[0] = cmd->slots[2].value.as_f32;
    pos[1] = cmd->slots[3].value.as_f32;
    pos[2] = cmd->slots[4].value.as_f32;
    pos[3] = 1.0f;

    vel[0] = cmd->slots[5].value.as_f32;
    vel[1] = cmd->slots[6].value.as_f32;
    vel[2] = cmd->slots[7].value.as_f32;
    vel[3] = 1.0f;

    scale[0] = cmd->slots[8].value.as_f32;
    scale[1] = cmd->slots[9].value.as_f32;
    scale[2] = cmd->slots[10].value.as_f32;
    scale[3] = 1.0f;

    color[0] = cmd->slots[11].value.as_f32;
    color[1] = cmd->slots[12].value.as_f32;
    color[2] = cmd->slots[13].value.as_f32;
    color[3] = cmd->slots[14].value.as_f32;

    effect_spawn_particle(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32, pos, vel, scale, color);
    cmd->active = 0;
}

void save_op_set_particle_params(SaveParticleCamCmd *cmd) {
    s32 i;

    for (i = 0; i < 8; i++) {
        effect_particle_params.values[i] = cmd->slots[i].value.as_s32;
    }
    for (i = 0; i < 7; i++) {
        effect_particle_extra.values[i] = cmd->slots[i + 8].value.as_f32;
    }
    effect_particle_extra.values[7] = cmd->extra.as_f32;
    cmd->active = 0;
}

void save_op_aim_camera_at_entity(SaveParticleCamCmd *cmd) {
    SaveTargetEntityPose *entity;
    f32 delta_x;
    f32 delta_y;
    f32 delta_z;

    if (cmd->state_flags & 1) {
        save_step_camera_aim(cmd);
        return;
    }

    cmd->state_flags = 0;
    entity = (SaveTargetEntityPose *)(s64)script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    if (entity == NULL) {
        cmd->active = 0;
        return;
    }

    delta_x = entity->pos[0] - game_camera.pos[0];
    delta_y = (entity->pos[1] - cmd->slots[2].value.as_f32) - game_camera.pos[1];
    delta_z = entity->pos[2] - game_camera.pos[2];
    if (save_init_camera_aim(cmd, delta_x, delta_y, delta_z) == 0) {
        save_step_camera_aim(cmd);
    }
}

s32 save_init_camera_aim(SaveParticleCamCmd *cmd, f32 delta_x, f32 delta_y, f32 delta_z) {
    f32 two_pi;
    f32 horiz_dist;
    f32 target_pitch;
    f32 target_yaw;
    f32 pitch_diff;
    f32 yaw_diff;
    f32 angle_dist;
    f32 step_rad;

    if (cmd->slots[3].value.as_f32 == 0.0f) {
        cmd->active = 0;
        return 1;
    }

    two_pi = 6.2831854820251465f;
    game_camera.rot[0] -= (f32)(s32)(game_camera.rot[0] / two_pi) * two_pi;
    game_camera.rot[1] -= (f32)(s32)(game_camera.rot[1] / two_pi) * two_pi;

    horiz_dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    target_pitch = atan2f(-delta_y, horiz_dist);
    cmd->target_pitch = target_pitch;
    pitch_diff = save_wrap_angle_rad(target_pitch - game_camera.rot[0]);
    cmd->step_pitch = pitch_diff;

    target_yaw = atan2f(-delta_x, -delta_z);
    cmd->target_yaw = target_yaw;
    yaw_diff = save_wrap_angle_rad(target_yaw - game_camera.rot[1]);
    cmd->step_yaw = yaw_diff;

    angle_dist = sqrtf((pitch_diff * pitch_diff) + (yaw_diff * yaw_diff));
    step_rad = save_ui_a_deg_to_rad(cmd->slots[3].value.as_f32);
    cmd->slots[3].value.as_f32 = step_rad;
    if (angle_dist <= 0.006135923322290182f) {
        cmd->active = 0;
        return 1;
    }

    cmd->timer = 0;
    cmd->step_pitch = (step_rad * cmd->step_pitch) / angle_dist;
    cmd->step_yaw = (step_rad * cmd->step_yaw) / angle_dist;
    if (cmd->slots[4].value.as_s32 < 2) {
        cmd->slots[4].value.as_s32 = 1;
    }
    cmd->state_flags |= 1;
    return 0;
}

void save_step_camera_aim(SaveParticleCamCmd *cmd) {
    s32 ramp_frames = cmd->slots[4].value.as_s32;
    f32 step_rad;

    cmd->timer += 1;
    if (cmd->timer < ramp_frames) {
        f32 scale;

        if (ramp_frames <= 0) {
            cmd->active = 0;
            return;
        }
        scale = (f32)cmd->timer / (f32)ramp_frames;
        game_camera.rot[0] += cmd->step_pitch * scale;
        game_camera.rot[1] += cmd->step_yaw * scale;
    } else {
        game_camera.rot[0] += cmd->step_pitch;
        game_camera.rot[1] += cmd->step_yaw;
    }

    step_rad = cmd->slots[3].value.as_f32;
    if (save_calc_camera_aim_dist_sq(cmd) <= (step_rad * step_rad)) {
        cmd->active = 0;
        game_camera.rot[0] = cmd->target_pitch;
        game_camera.rot[1] = cmd->target_yaw;
    } else if (cmd->timer >= 0x4B0) {
        cmd->active = 0;
    }
}

f32 save_calc_camera_aim_dist_sq(SaveParticleCamCmd *cmd) {
    f32 diff_pitch = save_wrap_angle_rad(cmd->target_pitch - game_camera.rot[0]);
    f32 diff_yaw = save_wrap_angle_rad(cmd->target_yaw - game_camera.rot[1]);

    return (diff_pitch * diff_pitch) + (diff_yaw * diff_yaw);
}
