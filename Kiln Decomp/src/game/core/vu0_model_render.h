/* VU0 scratchpad projection, lighting, and sphere environment-map model renderers. */
#ifndef ER_CORE_VU0_MODEL_RENDER_H
#define ER_CORE_VU0_MODEL_RENDER_H

#include "common.h"
#include "eeregs.h"
#include "gfx/model_matrix.h"
#include <libvu0.h>

#define VU0_MODEL_SPR_PROJ_VERTS         ((Vu0ModelProjVertex *)EE_SPR_BASE)
#define VU0_MODEL_SPR_SCRATCHPAD         ((Vu0ModelRenderScratchpad *)EE_SPR_BASE)
#define VU0_MODEL_SPR_FLUSH_LIMIT        0xFB1U
#define VU0_MODEL_CLIP_FLAG              0x8000U
#define VU0_MODEL_FOG_MAX                0xFF0U
#define VU0_MODEL_FOG_CLAMP_THRESHOLD    0xFF1
#define VU0_MODEL_SCREEN_X_MIN           0x6A20
#define VU0_MODEL_SCREEN_X_SPAN          0x2BC1U
#define VU0_MODEL_SCREEN_Y_MIN           0x76A0
#define VU0_MODEL_SCREEN_Y_MAX           0x8960
#define VU0_MODEL_TEX_SETUP_NLOOP        0x8003U
#define VU0_MODEL_TEX_SETUP_PRIM_REGS    0x10004000U
#define VU0_MODEL_TEX_SETUP_REG_AD       0xEU
#define VU0_MODEL_STRIP_REGS             0x412U
#define VU0_MODEL_STRIP_PRIM_BASE        0x30004000U
#define VU0_MODEL_PRIM_FGE_BIT           0x00100000U
#define VU0_MODEL_PRIM_ABE_BIT           0x00200000U
#define VU0_MODEL_PRIM_CTXT2_BIT         0x01000000U
#define VU0_MODEL_ENV_PRIM_BASE          0x31204000U
#define VU0_MODEL_ENV_TEX1               0x60ULL
#define VU0_MODEL_ENV_TEX0               0x8007CC05DD31F240ULL
#define VU0_MODEL_ENV_Z_BIAS             0x7D0

#define VU0_MODEL_GS_REG_TEX0_2          0x07
#define VU0_MODEL_GS_REG_CLAMP_2         0x09
#define VU0_MODEL_GS_REG_TEX1_2          0x15

typedef struct {
    f32 vec[4]; /* 0x00 */
} __attribute__((aligned(16))) Vu0ModelVec4f;

typedef struct {
    s32 vec[4]; /* 0x00 */
} __attribute__((aligned(16))) Vu0ModelVec4i;

typedef struct {
    s32 screen_x;   /* 0x00 */
    s32 screen_y;   /* 0x04 */
    u32 screen_z;   /* 0x08 */
    u32 clip_flags; /* 0x0C */
} Vu0ModelProjVertex; /* 0x10 */

typedef struct {
    s32 rgba[4]; /* 0x00 */
} Vu0ModelLitColor; /* 0x10 */

typedef struct {
    f32 tex_s; /* 0x00 */
    f32 tex_t; /* 0x04 */
    f32 tex_q; /* 0x08 */
    u32 pad;   /* 0x0C */
} Vu0ModelEnvUv; /* 0x10 */

typedef struct {
    u32 shared_vert_count; /* 0x00 */
    u32 shared_norm_count; /* 0x04 */
    u32 parent_part_idx;   /* 0x08 */
    u32 resolved;          /* 0x0C */
} Vu0ModelSeamRemap;       /* 0x10 */

typedef struct {
    u32 word0; /* 0x00 */
    u32 word1; /* 0x04 */
    u32 word2; /* 0x08 */
    u32 word3; /* 0x0C */
} Vu0ModelGifTag; /* 0x10 */

typedef struct {
    u16 vert_count; /* 0x00 */
    u16 pad02[2];   /* 0x02 */
    u16 prim_flags; /* 0x06 */
    u64 tex0;       /* 0x08 */
    u64 pad10;      /* 0x10 */
    u64 tex1;       /* 0x18 */
} Vu0ModelStripHeader; /* 0x20 */

typedef struct {
    u16 vert_index; /* 0x00 */
    u16 norm_index; /* 0x02 */
    u32 pad04;      /* 0x04 */
    f32 tex_u;      /* 0x08 */
    f32 tex_v;      /* 0x0C */
    u8 pad10[0x10]; /* 0x10 */
} Vu0ModelStripVertex; /* 0x20 */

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
} Vu0ModelGifVertex; /* 0x30 */

typedef struct {
    sceVu0FMATRIX mat;   /* 0x00 */
    sceVu0FVECTOR pos;   /* 0x40 */
    sceVu0FVECTOR rot;   /* 0x50 */
    sceVu0FVECTOR scale; /* 0x60 */
    u8 pad70[0x08];      /* 0x70 */
    u8 hidden;           /* 0x78 */
    u8 env_map_enabled;  /* 0x79 */
    u8 pad7A[0x26];      /* 0x7A */
} Vu0ModelPartNode;      /* 0xA0 */

typedef struct {
    u16 flags0;                   /* 0x000 */
    u16 flags;                    /* 0x002 */
    u16 part_count;               /* 0x004 */
    u16 mesh_count;               /* 0x006 */
    ModelPartDef *part_defs;      /* 0x008 */
    u32 pad0C;                    /* 0x00C */
    sceVu0FMATRIX view_mat;       /* 0x010 */
    sceVu0FMATRIX world_mat;      /* 0x050 */
    sceVu0FVECTOR pos;            /* 0x090 */
    sceVu0FVECTOR rot;            /* 0x0A0 */
    sceVu0FVECTOR scale;          /* 0x0B0 */
    u8 padC0[0x20];               /* 0x0C0 */
    Vu0ModelPartNode *part_nodes; /* 0x0E0 */
    ModelAnimState *anim;         /* 0x0E4 */
    u16 render_flags;             /* 0x0E8 */
    u16 flags2;                   /* 0x0EA */
    u8 *omd_packet_end;           /* 0x0EC */
    ModelOmdSlot *omd_slots;      /* 0x0F0 */
    Vu0ModelSeamRemap *op2_extra; /* 0x0F4 */
} Vu0ModelInstance;

typedef struct {
    sceVu0FMATRIX mvp_mat;      /* 0x00 */
    sceVu0FMATRIX light_mat;    /* 0x40 */
    u32 pad80[2];               /* 0x80 */
    s32 vert_count;             /* 0x88 */
    s32 norm_count;             /* 0x8C */
    Vu0ModelGifTag strip_tag;   /* 0x90 */
    Vu0ModelGifTag tex_setup_tag; /* 0xA0 */
    u8 padB0[0x24];             /* 0xB0 */
    ModelPartDef *cur_part_def; /* 0xD4 */
} Vu0ModelRenderScratchpad;

typedef struct {
    u8 pad00[0xE1];    /* 0x00 */
    u8 sky_fog_enable; /* 0xE1 */
    u8 padE2[0x02];    /* 0xE2 */
} Vu0ModelStageControl;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} Vu0ModelCameraView;

extern Vu0ModelStageControl *stage_control;
extern Vu0ModelCameraView game_camera;
extern sceVu0FMATRIX world_view_matrix;
extern sceVu0FMATRIX view_proj_matrix_a;
extern f32 stage_default_fog_terms[];
extern const Vu0ModelVec4f gfx_sky_default_color_f;
extern const Vu0ModelVec4i gfx_sky_default_color_i;
extern Vu0ModelProjVertex model_proj_vert_buf[];
extern Vu0ModelLitColor model_lit_color_buf[];
extern Vu0ModelEnvUv ring_pause_menu_buf[];
extern s32 display_context_state;
extern u32 spr_dma_buffers[2];

extern void GifDma_SendSprChain(u32 addr, u32 qwc);
extern void Vu0_ApplyMatrixNoTranslate(f32 *dst, void *matrix, f32 *vec);
extern void gfx_build_model_light_matrices(Vu0ModelInstance *model, sceVu0FMATRIX out_light_dir,
                                            sceVu0FMATRIX out_light_color);

void core_render_vu0_model_ctx2(Vu0ModelInstance *model);
void core_render_vu0_model_lit_envmap(Vu0ModelInstance *model);

#endif
