/* Offscreen planar shadow rendering, projective shadow casting, and OMD part matrix binding. */
#ifndef ER_GFX_OFFSCREEN_SHADOW_H
#define ER_GFX_OFFSCREEN_SHADOW_H

#include "common.h"
#include "eeregs.h"
#include "gfx/model_matrix.h"
#include "gfx/model_mesh_bind.h"
#include "gfx/spr_prim_draw.h"
#include <libvu0.h>

#define GFX_OFFSCREEN_SPR_PROJ_VERTS ((GfxSprProjVertex *)EE_SPR_BASE)
#define GFX_SHADOW_LARGE_MESH_VERTS  0x200
#define GFX_SHADOW_PROJ_DIST_PAD     600.0f
#define GFX_SHADOW_PROJ_Z_BIAS       1000000.0f
#define GFX_SHADOW_SPR_PACK_LIMIT    0xFA1U
#define GFX_OFFSCREEN_SPR_PACK_LIMIT 0xFF0U
#define GFX_SHADOW_TEX0              0x8007F40599307840ULL
#define GFX_OFFSCREEN_FRAME_REG      0x0A0401C2LL
#define GFX_OFFSCREEN_SCISSOR_REG    0x007E000100FE0001LL

typedef struct {
    s32 red;   /* 0x00 */
    s32 green; /* 0x04 */
    s32 blue;  /* 0x08 */
    s32 alpha; /* 0x0C */
} __attribute__((aligned(16))) GfxShadowRgbaQuad;

typedef struct {
    u8 pad00[0xE0];           /* 0x000 */
    sceVu0FVECTOR anchor_pos; /* 0x0E0 */
    u32 padF0;                /* 0x0F0 */
    f32 yaw;                  /* 0x0F4 */
} GfxShadowCasterModel;

typedef struct {
    u8 pad00[0x50];              /* 0x000 */
    sceVu0FMATRIX world_mat;     /* 0x050 */
    sceVu0FVECTOR pos;           /* 0x090 */
    u8 padA0[0x40];              /* 0x0A0 */
    GfxShadowCasterModel *model; /* 0x0E0 */
    u8 padE4[0x30];              /* 0x0E4 */
    f32 radius;                  /* 0x114 */
} GfxShadowCasterActor;

extern sceVu0FMATRIX gfx_zero_matrix;
extern sceVu0FVECTOR ring_pause_menu_buf[];
extern const GfxShadowRgbaQuad gfx_shadow_proj_rgba;
extern const GfxShadowRgbaQuad gfx_shadow_fill_rgba;

extern void core_propagate_part_matrix(ModelPartNode *part);
extern void core_gs_vram_copy_reverse(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height,
                              s32 dbp, s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y);

void gfx_draw_projected_shadow(ModelInstance *ground_model, GfxShadowCasterActor *caster, f32 shadow_scale);
void gfx_draw_offscreen_planar_shadow(ModelInstance *model);
void DrawEnv_PutOffscreen(void);
void gfx_bind_omd_part_matrices(ModelInstance *model);

#endif
