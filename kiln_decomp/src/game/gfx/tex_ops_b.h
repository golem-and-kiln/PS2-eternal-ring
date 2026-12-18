/* Model LOD packet selection and depth culling helpers. */
#ifndef ER_GFX_TEX_OPS_B_H
#define ER_GFX_TEX_OPS_B_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    u8 pad_00[0x10];         /* 0x000 */
    sceVu0FMATRIX view_mat;  /* 0x010 */
    sceVu0FMATRIX world_mat; /* 0x050 */
    u8 pad_90[0x5C];         /* 0x090 */
    u8 *omd_packet_end;      /* 0x0EC */
    u8 pad_F0[0x24];         /* 0x0F0 */
    f32 lod_dist;            /* 0x114 */
    u8 pad_118[0x3C];        /* 0x118 */
    u8 *sub_packet_end;      /* 0x154 */
    u8 pad_158[0x04];        /* 0x158 */
    f32 cull_depth;          /* 0x15C */
} TexOpsBModelInstance;

extern sceVu0FMATRIX world_view_matrix;

extern void gfx_bind_omd_part_matrices(TexOpsBModelInstance *inst);
extern void gfx_bind_sub_omd_part_matrices(TexOpsBModelInstance *inst);

u8 *tex_ops_b_select_lod_packet(TexOpsBModelInstance *inst);
s32 tex_ops_b_check_depth_cull(TexOpsBModelInstance *inst);

#endif
