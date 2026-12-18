/* Entity bone aiming, target range evaluation, and matrix-to-Euler conversions. */
#include "common.h"
#include "entity/entity_aim_euler.h"
#include <math.h>

static void entity_build_bone_aim_basis(sceVu0FMATRIX out_basis, EntityW31AActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, EntityAimLimits *limits) {
    sceVu0FMATRIX parent_inv;
    f32 world_pos[4];
    f32 delta[4];
    f32 up_dir[4];
    f32 proj[4];

    Vector_ApplyMatrix(world_pos, actor->bones[parent_idx].mat, actor->bones[bone_idx].pos);
    entity_act_h_transpose_matrix(parent_inv, actor->bones[parent_idx].mat);
    Vector_Subtract(delta, world_pos, target_pos);
    Vector_ApplyMatrix(out_basis[2], parent_inv, delta);
    if (limits != NULL) {
        entity_clamp_dir_angles(out_basis[2], out_basis[2], limits->pitch_min, limits->pitch_max, limits->yaw_min, limits->yaw_max);
    }
    Vector_Normalize(out_basis[2], out_basis[2]);
    up_dir[0] = 0.0f;
    up_dir[1] = 1.0f;
    up_dir[2] = 0.0f;
    up_dir[3] = 0.0f;
    Vector_ApplyMatrix(up_dir, parent_inv, entity_unit_up_vec);
    Vector_Scale(proj, out_basis[2], out_basis[2][0] * up_dir[0] + out_basis[2][1] * up_dir[1] + out_basis[2][2] * up_dir[2]);
    Vector_Subtract(out_basis[1], up_dir, proj);
    Vector_Normalize(out_basis[1], out_basis[1]);
    Vector_Cross(out_basis[0], out_basis[1], out_basis[2]);
}

static void entity_wrap_euler_angles(f32 *euler) {
    s32 i;

    for (i = 0; i < 3; i++) {
        while (PI < euler[i]) {
            euler[i] -= TWO_PI;
        }
        while (euler[i] < -PI) {
            euler[i] += TWO_PI;
        }
    }
}

void entity_calc_bone_aim_angles(f32 *out_angles, EntityW31AActor *actor, s32 bone_idx, f32 *world_pos) {
    f32 local_vec[4];
    f32 xz_len;

    entity_w31_a_world_to_bone_local(local_vec, actor, bone_idx, world_pos);
    xz_len = sqrtf(local_vec[0] * local_vec[0] + local_vec[2] * local_vec[2]);
    out_angles[0] = atan2f(-local_vec[1], xz_len);
    out_angles[1] = atan2f(local_vec[0], local_vec[2]);
    out_angles[2] = 0.0f;
    out_angles[3] = 0.0f;
}

f32 entity_calc_anchor_strafe_sign(EntityW31ACtrl *ctrl, s32 use_clamp) {
    EntityW31AActor *actor;
    f32 clamped_pos[4];
    f32 diff[4];

    actor = ctrl->actor;
    if (use_clamp != 0) {
        s32 clamped = entity_w36_h_clamp_pos_xz_box(clamped_pos, ctrl, actor->pos);

        if ((clamped | entity_w47_d_clamp_pos_radius(NULL, ctrl, clamped_pos)) != 0) {
            Vector_Subtract(diff, ctrl->anchor_pos, actor->pos);
            if ((diff[0] * actor->world_mat[0][0] + diff[2] * actor->world_mat[0][2]) >= 0.0f) {
                return -1.0f;
            }
            return 1.0f;
        }
    }
    if ((f64)entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos) < 0.0) {
        return 1.0f;
    }
    return -1.0f;
}

s32 entity_eval_target_range(EntityW31ACtrl *ctrl, EntityTargetRange *range) {
    EntityW31AActor *actor;
    f32 dist;
    s32 range_idx;

    actor = ctrl->actor;
    if (range->max_y < fabsf(player_eye_height_offset[0] - actor->pos[1])) {
        return 4;
    }
    if (range->max_angle < PI) {
        f32 yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
        f32 wrapped = actor->rot[1] + TWO_PI;
        f32 actor_yaw = (wrapped - (f32)(s32)(wrapped / TWO_PI) * TWO_PI) - PI;

        if (fabsf(entity_act_h_wrap_angle_diff(yaw, actor_yaw)) >= range->max_angle) {
            return 4;
        }
    }
    dist = Vec_DistanceXZ(actor->pos, ctrl->target_pos);
    for (range_idx = 0; range_idx < 4; range_idx++) {
        if (dist <= range->thresholds[range_idx]) {
            break;
        }
    }
    return range_idx;
}

s32 entity_clamp_dir_angles(f32 *out_vec, f32 *in_vec, f32 pitch_min, f32 pitch_max, f32 yaw_min, f32 yaw_max) {
    sceVu0FMATRIX rot_mat;
    f32 xz_len;
    f32 pitch;
    f32 yaw;
    f32 vec_len;
    s32 clamped = 0;

    xz_len = sqrtf(in_vec[0] * in_vec[0] + in_vec[2] * in_vec[2]);
    pitch = atan2f(-in_vec[1], xz_len);
    yaw = atan2f(in_vec[0], in_vec[2]);
    if (pitch < pitch_min) {
        pitch = pitch_min;
        clamped = 1;
    }
    if (pitch_max < pitch) {
        pitch = pitch_max;
        clamped = 1;
    }
    if (yaw < yaw_min) {
        yaw = yaw_min;
        clamped = 1;
    }
    if (yaw_max < yaw) {
        yaw = yaw_max;
        clamped = 1;
    }
    if (clamped != 0) {
        sceVu0RotMatrixX(rot_mat, identity_matrix, pitch);
        sceVu0RotMatrixY(rot_mat, rot_mat, yaw);
        vec_len = sqrtf(in_vec[0] * in_vec[0] + in_vec[1] * in_vec[1] + in_vec[2] * in_vec[2]);
        Vector_Scale(out_vec, rot_mat[2], vec_len);
    }
    return clamped;
}

void entity_aim_bone_clamped_rad(EntityW31AActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, EntityAimLimits *limits, f32 rate) {
    sceVu0FMATRIX basis;

    entity_build_bone_aim_basis(basis, actor, bone_idx, parent_idx, target_pos, limits);
    entity_ease_angles_toward_target(actor->bones[bone_idx].rot, basis, rate);
}

void entity_aim_bone_rolled_deg(EntityW31AActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, f32 *limits_deg, f32 rate, f32 pitch_offset_deg) {
    sceVu0FMATRIX basis;
    EntityAimLimits limits_rad;

    limits_rad.pitch_min = (limits_deg[0] * PI) / 180.0f;
    limits_rad.pitch_max = (limits_deg[1] * PI) / 180.0f;
    limits_rad.yaw_min = (limits_deg[2] * PI) / 180.0f;
    limits_rad.yaw_max = (limits_deg[3] * PI) / 180.0f;
    entity_build_bone_aim_basis(basis, actor, bone_idx, parent_idx, target_pos, &limits_rad);
    entity_act_h_rot_matrix_x(basis, basis, (pitch_offset_deg * PI) / 180.0f);
    entity_ease_angles_toward_target(actor->bones[bone_idx].rot, basis, rate);
}

void entity_matrix_to_euler_zyx(f32 *out_euler, sceVu0FMATRIX in_mat) {
    sceVu0FMATRIX mat;
    f32 probe[4];
    f32 axis_vec[4];
    f32 xy_len;
    s32 flip_sign = 1;

    sceVu0CopyMatrix(mat, in_mat);
    probe[0] = 1.0f;
    probe[1] = 0.0f;
    probe[2] = 0.0f;
    probe[3] = 0.0f;
    Vector_ApplyMatrix(axis_vec, mat, probe);
    if (axis_vec[0] >= 0.0f) {
        flip_sign = 0;
    }
    out_euler[2] = atan2f(axis_vec[1], axis_vec[0]);
    xy_len = sqrtf(axis_vec[0] * axis_vec[0] + axis_vec[1] * axis_vec[1]);
    out_euler[1] = atan2f(-axis_vec[2], xy_len);
    sceVu0RotMatrixZ(mat, mat, -out_euler[2]);
    sceVu0RotMatrixY(mat, mat, -out_euler[1]);
    probe[2] = 1.0f;
    probe[3] = 0.0f;
    probe[0] = 0.0f;
    probe[1] = 0.0f;
    Vector_ApplyMatrix(axis_vec, mat, probe);
    out_euler[0] = atan2f(-axis_vec[1], axis_vec[2]);
    if (flip_sign != 0) {
        out_euler[0] += PI;
        out_euler[1] = PI - out_euler[1];
        out_euler[2] += PI;
    }
    entity_wrap_euler_angles(out_euler);
}

void entity_matrix_to_euler_yzx(f32 *out_euler, sceVu0FMATRIX in_mat) {
    sceVu0FMATRIX mat;
    f32 probe[4];
    f32 axis_vec[4];
    f32 xz_len;

    sceVu0CopyMatrix(mat, in_mat);
    probe[0] = 1.0f;
    probe[1] = 0.0f;
    probe[2] = 0.0f;
    probe[3] = 0.0f;
    Vector_ApplyMatrix(axis_vec, mat, probe);
    out_euler[1] = -atan2f(axis_vec[2], axis_vec[0]);
    xz_len = sqrtf(axis_vec[0] * axis_vec[0] + axis_vec[2] * axis_vec[2]);
    out_euler[2] = atan2f(axis_vec[1], xz_len);
    sceVu0RotMatrixY(mat, mat, -out_euler[1]);
    sceVu0RotMatrixZ(mat, mat, -out_euler[2]);
    probe[2] = 1.0f;
    probe[0] = 0.0f;
    probe[1] = 0.0f;
    probe[3] = 0.0f;
    Vector_ApplyMatrix(axis_vec, mat, probe);
    out_euler[0] = atan2f(-axis_vec[1], axis_vec[2]);
    entity_wrap_euler_angles(out_euler);
}
