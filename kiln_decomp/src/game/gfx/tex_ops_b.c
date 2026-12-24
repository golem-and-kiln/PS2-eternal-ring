/* Model LOD packet selection and depth culling helpers. */
#include "common.h"
#include "hw/vu0_intrinsics.h"
#include "gfx/tex_ops_b.h"

static void tex_ops_b_transform_world_pos(TexOpsBModelInstance *inst) {
#ifdef __mips__
    er_hw_transform_world_pos(inst->view_mat, world_view_matrix, inst->world_mat);
#else
    sceVu0ApplyMatrix(inst->view_mat[3], world_view_matrix, inst->world_mat[3]);
#endif
}

u8 *tex_ops_b_select_lod_packet(TexOpsBModelInstance *inst) {
    tex_ops_b_transform_world_pos(inst);
    if (inst->view_mat[3][3] < 1024.0f) {
        gfx_bind_omd_part_matrices(inst);
        return inst->omd_packet_end;
    }
    gfx_bind_sub_omd_part_matrices(inst);
    return inst->sub_packet_end;
}

s32 tex_ops_b_check_depth_cull(TexOpsBModelInstance *inst) {
    if (inst->lod_dist > 400.0f) {
        return 1;
    }
    tex_ops_b_transform_world_pos(inst);
    if (inst->view_mat[3][3] < inst->cull_depth) {
        return 1;
    }
    return 0;
}
