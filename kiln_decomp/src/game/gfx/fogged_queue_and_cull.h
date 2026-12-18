/* Fogged scene draw-queue passes, VRAM framebuffer backup/restore, and model frustum culling. */
#ifndef ER_GFX_FOGGED_QUEUE_AND_CULL_H
#define ER_GFX_FOGGED_QUEUE_AND_CULL_H

#include "common.h"
#include "eeregs.h"
#include "gfx/fog_sky_strip_draw.h"
#include "gfx/gs_state.h"
#include "gfx/model_matrix.h"
#include "gfx/scene_draw_queue.h"
#include "gfx/spr_prim_draw.h"
#include "gfx/sprite_draw.h"
#include "math/vu0.h"
#include <libgraph.h>
#include <libvu0.h>

#define GFX_FB_BACKUP_VRAM_ADDR    0x1180
#define GFX_FB_PRIMARY_VRAM_ADDR   0x0000
#define GFX_FB_SECONDARY_VRAM_ADDR 0x08C0
#define GFX_FB_BUF_WIDTH           10
#define GFX_FB_TILE_W              64
#define GFX_FB_TILE_H              32
#define GFX_FB_TILE_COLS           10
#define GFX_FB_TILE_ROWS           7

#define GFX_CULL_SPR_PROJ_VERTS    ((GfxSprProjVertex *)EE_SPR_BASE)
#define GFX_CULL_SPR_MATRIX        ((f32 (*)[4])EE_SPR_BASE)

#define GFX_CULL_EYE_Z_MAX         1.701e+07f
#define GFX_CULL_EYE_Z_MID         1.67774e+07f
#define GFX_CULL_EYE_X_LIMIT       1024000.0f
#define GFX_CULL_DIST_XZ_SQ_MID    1440000.0f
#define GFX_CULL_DIST_XZ_SQ_NEAR   360000.0f

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} GfxCullCamera;

typedef struct {
    f32 far_dist_sq;
    s32 far_min_x;
    s32 far_max_x;
    s32 far_min_y;
    s32 far_max_y;
    s32 mid_min;
    s32 mid_max;
} GfxFrustumCullProfile;

extern s32 context1_buffer_half;
extern sceVu0FMATRIX camera_eye_view_matrix;
extern GfxCullCamera game_camera;
extern f32 stage_cull_distance;
extern f32 stage_cull_distance_sq;

extern void Vu0_SetModelMatrix(void *matrix, void *vec);
extern void core_gs_vram_copy_reverse(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height,
                              s32 dbp, s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y);

void gfx_render_fogged_scene_draw_queue(void);
void gfx_backup_framebuffer_vram(void);
void gfx_restore_framebuffer_vram(void);
s32 gfx_cull_model_vmd_bounds(ModelInstance *model);
s32 gfx_cull_stage_model_frustum(ModelInstance *model);
s32 gfx_cull_prop_model_frustum(ModelInstance *model);

#endif
