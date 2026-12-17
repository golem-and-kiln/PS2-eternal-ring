/* Serpent tail pitch easing and head target helpers (part 1: 0x0013FF70 - 0x0014024F). */
#include "common.h"
#include "collision/collision_act_c.h"
#include "math/vu0.h"
#include <libvu0.h>

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void ModelXform_BuildPartMatrix(void *unused, void *part, sceVu0FMATRIX out_mat);
extern void entity_actor_calc_local_delta(f32 *out_delta, void *actor, f32 *local_delta);
extern s32 debug_adjust_f32(u16 buttons, u16 inc_mask, u16 dec_mask, f32 *target, s32 wrap, f32 step, f32 min_val, f32 max_val);

extern f32 entity_act_h_step_angle_toward(f32 *value, f32 target, f32 rate);
extern void entity_matrix_to_euler_zyx(f32 *out, sceVu0FMATRIX mat);
extern void entity_matrix_to_euler_yzx(f32 *out, sceVu0FMATRIX mat);

s32 collision_act_c_ease_tail_pitch_zero(CollisionActCCtrl *ctrl, CollisionActCActor *actor, f32 rate) {
    f32 angles[4];
    sceVu0FMATRIX bone_mat;
    s32 bone_idx;

    (void)ctrl;

    for (bone_idx = 0x11; bone_idx < 0x17; bone_idx++) {
        ModelXform_BuildPartMatrix(actor, &actor->model->bones[bone_idx], bone_mat);
        entity_matrix_to_euler_zyx(angles, bone_mat);
        if (angles[0] != 0.0f) {
            if (entity_act_h_step_angle_toward(&angles[0], 0.0f, rate) == 0.0f) {
                angles[0] = 0.0f;
            }
            sceVu0RotMatrixX(bone_mat, identity_matrix, angles[0]);
            sceVu0RotMatrixY(bone_mat, bone_mat, angles[1]);
            entity_matrix_to_euler_yzx(actor->model->bones[bone_idx].euler, bone_mat);
            if (angles[0] != 0.0f) {
                return 0;
            }
        }
    }
    return 1;
}

void collision_act_c_calc_head_target(f32 *out_pos, CollisionActCCtrl *ctrl, CollisionActCActor *actor) {
    f32 offset[4];

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 0.0f;
    if (Vec_DistanceXZ(ctrl->target_pos, actor->model->bones[17].mat[3]) < serpent_boss_close_range) {
        offset[1] = -serpent_head_close_y_offset;
        offset[2] = -serpent_boss_head_target_offset_z * 0.5f;
    } else {
        offset[2] = -serpent_boss_head_target_offset_z;
    }
    Vector_ApplyMatrix(out_pos, actor->model->bones[23].mat, offset);
    Vector_Add(out_pos, out_pos, actor->model->bones[23].mat[3]);
    if (actor->pos[1] < out_pos[1]) {
        out_pos[1] = actor->pos[1];
    }
}

void collision_act_c_debug_move_head(f32 *out_pos, CollisionActCCtrl *ctrl, CollisionActCActor *actor) {
    f32 local_delta[4];
    f32 min_val;
    f32 max_val;

    (void)ctrl;

    local_delta[0] = 0.0f;
    local_delta[1] = 0.0f;
    local_delta[2] = 0.0f;
    local_delta[3] = 0.0f;
    min_val = serpent_debug_head_min_offset[0];
    max_val = serpent_debug_move_max_delta[0];
    debug_adjust_f32(pad_debug_buttons_held, 0x20, 0x80, &local_delta[0], 0, collision_debug_head_move_step, min_val, max_val);
    debug_adjust_f32(pad_debug_buttons_held, 0x200, 0x800, &local_delta[1], 0, collision_debug_head_move_step, min_val, max_val);
    debug_adjust_f32(pad_debug_buttons_held, 0x10, 0x40, &local_delta[2], 0, collision_debug_head_move_step, min_val, max_val);
    entity_actor_calc_local_delta(out_pos, actor, local_delta);
    Vector_Add(out_pos, out_pos, actor->model->bones[23].mat[3]);
}
