/* World-to-bone-local coordinate transform helper (0x0012CBF8 - 0x0012CC68). */
#include "common.h"
#include "entity/entity_w31_a.h"

void entity_w31_a_world_to_bone_local(f32 *out_vec, EntityW31AActor *actor, s32 bone_idx, f32 *world_pos) {
    sceVu0FMATRIX bone_mat;
    sceVu0FMATRIX inv_mat;
    f32 delta[4];

    entity_w31_a_copy_bone_matrix(bone_mat, actor, bone_idx);
    Vector_Subtract(delta, world_pos, bone_mat[3]);
    entity_act_h_transpose_matrix(inv_mat, bone_mat);
    Vector_ApplyMatrix(out_vec, inv_mat, delta);
}
