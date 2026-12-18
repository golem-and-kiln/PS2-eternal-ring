/* Entity local/world transform and bone offset helpers (0x0012FFD8 - 0x001301F8). */
#include "common.h"
#include "entity/entity_ctrl.h"
#include "math/vu0.h"

extern void entity_w31_a_build_actor_view_matrix(EntityCtrlActor *actor);
extern void entity_w31_a_bone_offset_to_world_neg(f32 *out, EntityCtrlActor *actor, s32 bone_idx, f32 *offset);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *bone);

void entity_actor_calc_local_delta(f32 *out_delta, EntityCtrlActor *actor, f32 *local_delta) {
    f32 flipped[4];

    flipped[0] = -local_delta[0];
    flipped[1] = local_delta[1];
    flipped[2] = -local_delta[2];
    flipped[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(out_delta, actor->world_mat, flipped);
}

void entity_actor_calc_forward_delta(f32 *out_delta, EntityCtrlActor *actor, f32 speed) {
    f32 local_delta[4];
    f32 flipped[4];

    local_delta[0] = 0.0f;
    local_delta[1] = 0.0f;
    local_delta[2] = speed;
    local_delta[3] = 0.0f;
    flipped[0] = -local_delta[0];
    flipped[1] = local_delta[1];
    flipped[2] = -local_delta[2];
    flipped[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(out_delta, actor->world_mat, flipped);
}

void entity_actor_calc_strafe_delta(f32 *out_delta, EntityCtrlActor *actor, f32 strafe_speed, f32 forward_speed) {
    f32 local_delta[4];
    f32 flipped[4];

    local_delta[0] = strafe_speed;
    local_delta[1] = 0.0f;
    local_delta[2] = forward_speed;
    local_delta[3] = 0.0f;
    flipped[0] = -local_delta[0];
    flipped[1] = local_delta[1];
    flipped[2] = -local_delta[2];
    flipped[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(out_delta, actor->world_mat, flipped);
}

void entity_bone_offset_xz_to_world(f32 *out_pos, EntityCtrlActor *actor, s32 bone_idx, f32 offset_x, f32 offset_z) {
    f32 local_pos[4];

    local_pos[0] = offset_x;
    local_pos[1] = 0.0f;
    local_pos[2] = offset_z;
    local_pos[3] = 0.0f;
    entity_w31_a_bone_offset_to_world_neg(out_pos, actor, bone_idx, local_pos);
}

void entity_bone_offset_yz_to_world(f32 *out_pos, EntityCtrlActor *actor, s32 bone_idx, f32 offset_y, f32 offset_z) {
    f32 local_pos[4];

    local_pos[0] = 0.0f;
    local_pos[1] = offset_y;
    local_pos[2] = offset_z;
    local_pos[3] = 0.0f;
    entity_w31_a_bone_offset_to_world_neg(out_pos, actor, bone_idx, local_pos);
}

void entity_actor_world_to_local_delta(f32 *out_delta, EntityCtrlActor *actor, f32 *local_delta) {
    sceVu0FMATRIX inv_mat;
    f32 flipped[4];

    flipped[0] = -local_delta[0];
    flipped[1] = local_delta[1];
    flipped[2] = -local_delta[2];
    flipped[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    entity_act_h_transpose_matrix(inv_mat, actor->world_mat);
    Vector_ApplyMatrix(out_delta, inv_mat, flipped);
}
