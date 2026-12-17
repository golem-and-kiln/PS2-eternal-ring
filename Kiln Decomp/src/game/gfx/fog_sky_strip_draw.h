/* Scratchpad fogged model strip and sky dome mesh renderers. */
#ifndef ER_GFX_FOG_SKY_STRIP_DRAW_H
#define ER_GFX_FOG_SKY_STRIP_DRAW_H

#include "common.h"
#include "eeregs.h"
#include "gfx/model_matrix.h"
#include "gfx/spr_prim_draw.h"
#include <libvu0.h>

#define GFX_FOG_SKY_SPR_PROJ_VERTS ((GfxSprProjVertex *)EE_SPR_BASE)
#define GFX_FOG_MAX_VAL            0xFF0
#define GFX_FOG_CLAMP_THRESHOLD    0xFF1
#define GFX_SKY_RADIAL_FOG_BASE    8192.0f
#define GFX_SKY_RADIAL_FOG_SCALE   0.125f
#define GFX_SKY_FAR_Z              65536.0f

typedef struct {
    f32 vec[4]; /* 0x00 */
} __attribute__((aligned(16))) GfxFogSkyVec4f;

typedef struct {
    s32 vec[4]; /* 0x00 */
} __attribute__((aligned(16))) GfxFogSkyVec4i;

typedef struct {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
    f32 w; /* 0x0C */
} GfxFogSkyVertex;

typedef struct {
    u8 pad00[0x0C];   /* 0x00 */
    s32 sky_y_offset; /* 0x0C */
    u8 pad10[0x10];   /* 0x10 */
} GfxFogSkyStageMeta; /* 0x20 */

typedef struct {
    u8 pad00[0xC8];    /* 0x00 */
    f32 fog_near;      /* 0xC8 */
    f32 fog_far;       /* 0xCC */
    u8 padD0[0x11];    /* 0xD0 */
    u8 sky_fog_enable; /* 0xE1 */
    u8 padE2[0x02];    /* 0xE2 */
} GfxFogSkyStageControl;

extern f32 gfx_sky_base_color_vec[];
extern GfxFogSkyStageMeta stage_meta_table[];
extern f32 stage_default_fog_terms[];
extern const GfxFogSkyVec4f gfx_sky_default_color_f;
extern const GfxFogSkyVec4i gfx_sky_default_color_i;
extern GfxFogSkyStageControl *stage_control;
extern s32 current_stage_id;

extern void GifDma_SendSprChain(u32 addr, u32 qwc);
extern void LightMatrix_BuildScaled(void *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);

void gfx_draw_fogged_model_strips(ModelInstance *model, void *color);
void gfx_draw_fogged_model_strips_opaque(ModelInstance *model, void *color);
void gfx_draw_sky_dome_model(ModelInstance *model, s32 build_sky_billboard);

#endif
