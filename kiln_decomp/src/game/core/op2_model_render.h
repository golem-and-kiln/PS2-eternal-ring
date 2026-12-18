/* OP2 seam-stitched model VU0 projection, lighting, and scratchpad GIF DMA rendering. */
#ifndef ER_CORE_OP2_MODEL_RENDER_H
#define ER_CORE_OP2_MODEL_RENDER_H

#include "common.h"
#include "eeregs.h"
#include "gfx/model_matrix.h"
#include <libvu0.h>

#define OP2_RENDER_SPR_PROJ_VERTS       ((Op2RenderProjVertex *)EE_SPR_BASE)
#define OP2_RENDER_SPR_VERT_NORM_LIMIT  0x200
#define OP2_RENDER_SPR_FLUSH_LIMIT      0xFB1U
#define OP2_RENDER_CLIP_FLAG            0x8000U
#define OP2_RENDER_FOG_MAX              0xFF0U
#define OP2_RENDER_FOG_CLAMP_THRESHOLD  0xFF1
#define OP2_RENDER_SCREEN_X_MIN         0x6A20
#define OP2_RENDER_SCREEN_X_SPAN        0x2BC1U
#define OP2_RENDER_SCREEN_Y_MIN         0x76A0
#define OP2_RENDER_SCREEN_Y_MAX         0x8960
#define OP2_RENDER_TEX_SETUP_NLOOP      0x8003U
#define OP2_RENDER_TEX_SETUP_PRIM_REGS  0x10004000U
#define OP2_RENDER_TEX_SETUP_REG_AD     0xEU
#define OP2_RENDER_STRIP_REGS           0x412U
#define OP2_RENDER_STRIP_PRIM_BASE      0x30004000U
#define OP2_RENDER_PRIM_CONTEXT_FOG_ON  0x00300000U
#define OP2_RENDER_PRIM_CONTEXT_FOG_OFF 0x00200000U

typedef struct {
    s32 screen_x;   /* 0x00 */
    s32 screen_y;   /* 0x04 */
    u32 screen_z;   /* 0x08 */
    u32 clip_flags; /* 0x0C */
} Op2RenderProjVertex; /* 0x10 */

typedef struct {
    s32 rgba[4];    /* 0x00 */
} Op2RenderLitColor; /* 0x10 */

typedef struct {
    u32 shared_vert_count; /* 0x00 */
    u32 shared_norm_count; /* 0x04 */
    u32 parent_part_idx;   /* 0x08 */
    u32 resolved;          /* 0x0C */
} Op2RenderSeamRemap;     /* 0x10 */

typedef struct {
    u32 word0; /* 0x00 */
    u32 word1; /* 0x04 */
    u32 word2; /* 0x08 */
    u32 word3; /* 0x0C */
} Op2RenderGifTag; /* 0x10 */

typedef struct {
    u16 vert_count; /* 0x00 */
    u16 pad02[2];   /* 0x02 */
    u16 prim_flags; /* 0x06 */
    u64 tex0;       /* 0x08 */
    u64 pad10;      /* 0x10 */
    u64 tex1;       /* 0x18 */
} Op2RenderStripHeader; /* 0x20 */

typedef struct {
    u16 vert_index; /* 0x00 */
    u16 norm_index; /* 0x02 */
    u32 pad04;      /* 0x04 */
    f32 tex_u;      /* 0x08 */
    f32 tex_v;      /* 0x0C */
    u8 pad10[0x10]; /* 0x10 */
} Op2RenderStripVertex; /* 0x20 */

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
} Op2RenderGifVertex; /* 0x30 */

typedef struct {
    u8 pad00[0xE1];    /* 0x00 */
    u8 sky_fog_enable; /* 0xE1 */
    u8 padE2[0x02];    /* 0xE2 */
} Op2RenderStageControl;

extern Op2RenderStageControl *stage_control;
extern f32 stage_default_fog_terms[];
extern Op2RenderProjVertex model_proj_vert_buf[];
extern Op2RenderLitColor model_lit_color_buf[];
extern s32 display_context_state;
extern u32 spr_dma_buffers[2];

extern void GifDma_SendSprChain(u32 addr, u32 qwc);
extern void gfx_build_model_light_matrices(ModelInstance *model, sceVu0FMATRIX out_light_dir, sceVu0FMATRIX out_light_color);

void core_render_op2_model(ModelInstance *model);

#endif
