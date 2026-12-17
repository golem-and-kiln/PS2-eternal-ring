/* Hierarchical part matrix propagation, VIF1 model DMA submission, and scratchpad GIF sprite/quad drawers. */
#ifndef ER_CORE_VIF1_MODEL_AND_SPR_DRAW_H
#define ER_CORE_VIF1_MODEL_AND_SPR_DRAW_H

#include "common.h"
#include "eeregs.h"
#include <libvu0.h>

#define CORE_VIF1_SPR_WORK        ((CoreSprDrawWork *)EE_SPR_BASE)
#define CORE_VIF1_DMA_CALL        0x20000000U
#define CORE_VIF1_UNPACK_VIEW     0x6C040000U
#define CORE_VIF1_UNPACK_LIGHT    0x6C04000CU
#define CORE_VIF1_UNPACK_COLOR    0x6C040010U
#define CORE_VIF1_UNPACK_FOG      0x6C010014U
#define CORE_VIF1_UNPACK_EXTRA_A  0x6C010040U
#define CORE_VIF1_UNPACK_EXTRA_B  0x6C010041U

#define CORE_SPR_AD_TAG_REGS      0x10004000U
#define CORE_SPR_REG_AD           0x0EU
#define CORE_SPR_FLAT_REGS        0x41U
#define CORE_SPR_TEX_REGS         0x412U
#define CORE_GS_REG_TEXCLUT       0x1CULL

typedef struct CoreVif1PartNode {
    sceVu0FMATRIX mat;                /* 0x00 */
    u8 pad_40[0x30];                  /* 0x40 */
    struct CoreVif1PartNode *child;   /* 0x70 */
    struct CoreVif1PartNode *sibling; /* 0x74 */
    u8 pad_78[0x28];                  /* 0x78 */
} CoreVif1PartNode;                   /* 0xA0 */

typedef struct {
    u8 pad_00[0xC0]; /* 0x00 */
    f32 fog_vec[4];  /* 0xC0 */
} CoreVif1StageControl;

typedef struct {
    u32 word0; /* 0x00 */
    u32 word1; /* 0x04 */
    u32 word2; /* 0x08 */
    u32 word3; /* 0x0C */
} CoreSprGifTag; /* 0x10 */

typedef struct {
    s32 pos_x; /* 0x00 */
    s32 pos_y; /* 0x04 */
    s32 pos_z; /* 0x08 */
    s32 pad;   /* 0x0C */
} CoreSprVertex; /* 0x10 */

typedef struct {
    s32 rgba_r; /* 0x00 */
    s32 rgba_g; /* 0x04 */
    s32 rgba_b; /* 0x08 */
    s32 rgba_a; /* 0x0C */
    s32 xyz_x;  /* 0x10 */
    s32 xyz_y;  /* 0x14 */
    s32 xyz_z;  /* 0x18 */
    s32 xyz_f;  /* 0x1C */
} CoreSprFlatVertex; /* 0x20 */

typedef struct {
    f32 st_s;   /* 0x00 */
    f32 st_t;   /* 0x04 */
    f32 st_q;   /* 0x08 */
    u32 st_pad; /* 0x0C */
    s32 rgba_r; /* 0x10 */
    s32 rgba_g; /* 0x14 */
    s32 rgba_b; /* 0x18 */
    s32 rgba_a; /* 0x1C */
    s32 xyz_x;  /* 0x20 */
    s32 xyz_y;  /* 0x24 */
    s32 xyz_z;  /* 0x28 */
    s32 xyz_f;  /* 0x2C */
} CoreSprTexturedVertex; /* 0x30 */

typedef struct {
    u8 pad_00[0x90];             /* 0x00 */
    CoreSprGifTag prim_tag;      /* 0x90 */
    CoreSprGifTag tex_setup_tag; /* 0xA0 */
    CoreSprGifTag tex_clut_tag;  /* 0xB0 */
    u8 pad_C0[0x20];             /* 0xC0 */
    u8 *line_pkt_cursor;         /* 0xE0 */
    u8 *pkt_cursor;              /* 0xE4 */
} CoreSprDrawWork;

extern CoreVif1StageControl *stage_control;
extern sceVu0FMATRIX world_view_matrix;
extern f32 stage_default_fog_terms[];
extern s32 display_context_state;
extern u32 spr_dma_buffers[2];
extern u32 core_vif1_lit_packet_buf[];
extern u32 core_vif1_model_packet_buf[];

extern void FlushCache(s32 mode);
extern void GifDma_SendSprChain(u32 addr, u32 qwc);
extern void gfx_bind_omd_part_matrices(void *slot);

void core_propagate_part_matrix(CoreVif1PartNode *part);
void core_send_vif1_lit_model_packet(u8 *packet_end, sceVu0FMATRIX *view_mat, sceVu0FMATRIX light_mat,
                                     sceVu0FMATRIX color_mat, f32 *extra_a, f32 *extra_b, void *slot);
void core_send_vif1_model_packet(u8 *packet_end, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat, void *slot);
void core_draw_tex_sprite_ctx1(s32 *color, CoreSprVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
void core_draw_tex_sprite_ctx2(s32 *color, CoreSprVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
void core_draw_flat_screen_prim(s32 *color, CoreSprVertex *verts, u32 prim);
void core_draw_tex_quad_rgba(s32 *colors, CoreSprVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);

#endif
