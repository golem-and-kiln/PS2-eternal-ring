/* Entity bone transforms, aim angles, and spell spawn helpers (0x0012C630 - 0x0012CB70). */
#include "common.h"
#include "entity/entity_w31_a.h"

void *entity_w31_a_spawn_aimed_bone_spell(EntityW31ACtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx, f32 *local_offset) {
    f32 spawn_pos[4];
    f32 aim_angles[4];
    f32 wrapped_yaw;

    entity_w31_a_bone_offset_to_world_neg(spawn_pos, ctrl->actor, bone_idx, local_offset);
    Vector_Add(spawn_pos, ctrl->actor->bones[bone_idx].mat[3], spawn_pos);
    entity_ctrl_calc_aim_angles(ctrl, aim_angles, spawn_pos);
    wrapped_yaw = aim_angles[1] + TWO_PI;
    aim_angles[1] = (wrapped_yaw - (f32)(s32)(wrapped_yaw / TWO_PI) * TWO_PI) - PI;
    return entity_spawn_actor_spell(ctrl, effect_id, attack_idx, spawn_pos, aim_angles);
}

void entity_w31_a_spawn_bone_spell_simple(s8 effect_id, EntityW31AActor *actor, s32 bone_idx, f32 *local_offset) {
    f32 spawn_pos[4];

    entity_w31_a_bone_offset_to_world_neg(spawn_pos, actor, bone_idx, local_offset);
    Vector_Add(spawn_pos, actor->pos, spawn_pos);
    effect_w29_b_spawn_spell(effect_id, spawn_pos, actor->rot, 0, 0);
}

void entity_w31_a_build_actor_view_matrix(EntityW31AActor *actor) {
    ModelXform_BuildXyzViewMatrix(actor, actor->pos, actor->rot, actor->scale);
}

void entity_w31_a_update_actor_matrices(EntityW31AActor *actor) {
    ModelXform_BuildInstanceMatrix(actor);
    entity_w31_a_update_bone_tree(actor->bones, actor->world_mat);
}

void entity_w31_a_build_bone_matrix(EntityW31ABone *bone, sceVu0FMATRIX parent_mat) {
    f32 angle_x;
    f32 angle_z;
    f32 angle_y;

    angle_x = bone->rot[0] + PI;
    sceVu0RotMatrixX(bone->mat, identity_matrix, (angle_x - (f32)(s32)(angle_x / TWO_PI) * TWO_PI) - PI);
    angle_z = bone->rot[2] + PI;
    sceVu0RotMatrixZ(bone->mat, bone->mat, (angle_z - (f32)(s32)(angle_z / TWO_PI) * TWO_PI) - PI);
    angle_y = bone->rot[1] + PI;
    sceVu0RotMatrixY(bone->mat, bone->mat, (angle_y - (f32)(s32)(angle_y / TWO_PI) * TWO_PI) - PI);
    sceVu0TransMatrix(bone->mat, bone->mat, bone->pos);
    Matrix_Multiply(bone->mat, parent_mat, bone->mat);
}

void entity_w31_a_update_bone_tree(EntityW31ABone *bone, sceVu0FMATRIX parent_mat) {
    entity_w31_a_build_bone_matrix(bone, parent_mat);
    if (bone->sibling != NULL) {
        entity_w31_a_update_bone_tree(bone->sibling, parent_mat);
    }
    if (bone->child != NULL) {
        entity_w31_a_update_bone_tree(bone->child, bone->mat);
    }
}

void entity_w31_a_bone_offset_to_local(f32 *out_vec, EntityW31AActor *actor, s32 bone_idx, f32 *in_vec) {
    sceVu0FMATRIX transposed_mat;
    sceVu0FMATRIX bone_mat;
    f32 neg_vec[4];

    neg_vec[3] = 0.0f;
    neg_vec[1] = in_vec[1];
    neg_vec[0] = -in_vec[0];
    neg_vec[2] = -in_vec[2];
    entity_w31_a_build_actor_view_matrix(actor);
    entity_w31_a_copy_bone_matrix(bone_mat, actor, bone_idx);
    entity_act_h_transpose_matrix(transposed_mat, bone_mat);
    Vector_ApplyMatrix(out_vec, transposed_mat, neg_vec);
}

void entity_w31_a_bone_offset_to_world_neg(f32 *out_vec, EntityW31AActor *actor, s32 bone_idx, f32 *in_vec) {
    sceVu0FMATRIX bone_mat;
    f32 neg_vec[4];

    entity_w31_a_build_actor_view_matrix(actor);
    entity_w31_a_copy_bone_matrix(bone_mat, actor, bone_idx);
    neg_vec[0] = -in_vec[0];
    neg_vec[1] = in_vec[1];
    neg_vec[2] = -in_vec[2];
    neg_vec[3] = 0.0f;
    Vector_ApplyMatrix(out_vec, bone_mat, neg_vec);
}

void entity_w31_a_actor_forward_offset(f32 *out_vec, EntityW31AActor *actor, f32 offset_z) {
    f32 local_dir[4];
    f32 neg_dir[4];

    local_dir[0] = 0.0f;
    local_dir[1] = 0.0f;
    local_dir[2] = offset_z;
    local_dir[3] = 0.0f;
    neg_dir[0] = -local_dir[0];
    neg_dir[1] = local_dir[0];
    neg_dir[2] = -local_dir[2];
    neg_dir[3] = local_dir[0];
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(out_vec, actor->world_mat, neg_dir);
}

void entity_w31_a_copy_bone_matrix(sceVu0FMATRIX out_mat, EntityW31AActor *actor, s32 bone_idx) {
    sceVu0CopyMatrix(out_mat, actor->bones[bone_idx].mat);
}

void entity_w31_a_copy_bone_pos(f32 *out_pos, EntityW31AActor *actor, s32 bone_idx) {
    Vector_Copy(out_pos, actor->bones[bone_idx].mat[3]);
}

void entity_w31_a_get_bone_pos_and_angles(f32 *out_pos, f32 *out_angles, EntityW31AActor *actor, s32 bone_idx) {
    sceVu0FMATRIX bone_mat;

    tex_ops_c_calc_part_angles(actor, bone_idx, out_angles);
    entity_w31_a_copy_bone_matrix(bone_mat, actor, bone_idx);
    Vector_Copy(out_pos, bone_mat[3]);
}
