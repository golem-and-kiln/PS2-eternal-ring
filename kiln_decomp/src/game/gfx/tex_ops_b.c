/* Model LOD packet selection and depth culling helpers. */
#include "common.h"
#include "gfx/tex_ops_b.h"

static void tex_ops_b_transform_world_pos(TexOpsBModelInstance *inst) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf25, 0x30(%2)\n"
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x10(%1)\n"
        "lqc2 $vf3, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "vmulax.xyzw ACC, $vf1, $vf25x\n"
        "vmadday.xyzw ACC, $vf2, $vf25y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf25z\n"
        "vmaddw.xyzw $vf25, $vf4, $vf25w\n"
        "sqc2 $vf25, 0x30(%0)\n"
        : : "r"(inst->view_mat), "r"(world_view_matrix), "r"(inst->world_mat) : "memory");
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
