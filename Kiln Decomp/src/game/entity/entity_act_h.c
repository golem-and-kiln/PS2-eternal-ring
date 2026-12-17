/* Entity math, angle wrapping/easing, and matrix helpers (0x0012E6B8 - 0x0012EBAC). */
#include "common.h"
#include "entity/entity_act_h.h"
#include <libvu0.h>
#include <stdlib.h>

f32 entity_act_h_rand_signed_range_f32(f32 min_val, f32 max_val) {
    f32 value;
    f32 span;

    value = min_val;
    span = max_val - value;
    if (span != 0.0f) {
        value += (span * (f32)(rand() & 0x7F)) / 127.0f;
    }
    return ((rand() % 100) < 50) ? -value : value;
}

u32 entity_act_h_project_fixed4_check_z(s32 *screen_out, f32 *world_pos) {
    s32 coord_z;

    Vu0_SetModelMatrix(world_pos, screen_out);
    coord_z = screen_out[2] >> 4;
    screen_out[0] = (screen_out[0] >> 4) - 0x800;
    screen_out[1] = (screen_out[1] >> 4) - 0x800;
    screen_out[2] = coord_z;
    return (u32)~coord_z >> 31;
}

f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b) {
    f32 diff;

    diff = angle_a - angle_b;
    while (PI < diff) {
        diff -= TWO_PI;
    }
    while (diff < -PI) {
        diff += TWO_PI;
    }
    return diff;
}

f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate) {
    f32 diff;

    if (rate <= 1.0f) {
        *angle_ptr = target_angle;
        return 0.0f;
    }
    diff = entity_act_h_wrap_angle_diff(target_angle, *angle_ptr);
    *angle_ptr += diff / rate;
    while (PI < *angle_ptr) {
        *angle_ptr -= TWO_PI;
    }
    while (*angle_ptr < -PI) {
        *angle_ptr += TWO_PI;
    }
    return diff;
}

f32 entity_act_h_step_angle_toward(f32 *angle_ptr, f32 target_angle, f32 step) {
    f32 angle;
    f32 diff;
    f32 next_diff;

    angle = *angle_ptr;
    diff = entity_act_h_wrap_angle_diff(target_angle, angle);
    if (diff == 0.0f) {
        return 0.0f;
    }
    if (diff < 0.0f) {
        angle -= step;
    } else {
        angle += step;
    }
    next_diff = entity_act_h_wrap_angle_diff(target_angle, angle);
    if ((diff * next_diff) <= 0.0f) {
        angle = target_angle;
        next_diff = 0.0f;
    }
    while (PI < angle) {
        angle -= TWO_PI;
    }
    while (angle < -PI) {
        angle += TWO_PI;
    }
    *angle_ptr = angle;
    return next_diff;
}

void entity_act_h_ease_f32_clamped(f32 *value_ptr, f32 target, f32 factor, f32 max_step) {
    f32 cur;
    f32 delta;

    cur = *value_ptr;
    delta = (target - cur) * factor;
    if (delta < -max_step) {
        *value_ptr = cur - max_step;
        return;
    }
    if (max_step < delta) {
        *value_ptr = cur + max_step;
        return;
    }
    *value_ptr = cur + delta;
}

s32 entity_act_h_add_clamped_s32(s32 *value_ptr, s32 delta, s32 limit) {
    s32 value;
    s32 clamped;

    value = *value_ptr + delta;
    clamped = 0;
    if (limit < value) {
        value = limit;
        clamped = 1;
    }
    if (value < -limit) {
        value = -limit;
        clamped = -1;
    }
    *value_ptr = value;
    return clamped;
}

s32 entity_act_h_add_clamped_f32(f32 *value_ptr, f32 delta, f32 limit) {
    f32 value;
    s32 clamped;

    value = *value_ptr + delta;
    clamped = 0;
    if (limit < value) {
        value = limit;
        clamped = 1;
    }
    if (value < -limit) {
        value = -limit;
        clamped = -1;
    }
    *value_ptr = value;
    return clamped;
}

void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat) {
    sceVu0FMATRIX local;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            local[i][j] = in_mat[j][i];
        }
    }
    sceVu0CopyMatrix(out_mat, local);
}

void entity_act_h_rot_matrix_x(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat, f32 angle) {
    sceVu0FMATRIX rot_mat;

    sceVu0RotMatrixX(rot_mat, identity_matrix, angle);
    Matrix_Multiply(out_mat, in_mat, rot_mat);
}
