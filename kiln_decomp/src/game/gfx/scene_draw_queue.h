/* Scene model/sprite draw queue, OMD part matrix binding, and point-light/flash matrices. */
#ifndef ER_GFX_SCENE_DRAW_QUEUE_H
#define ER_GFX_SCENE_DRAW_QUEUE_H

#include "common.h"
#include "gfx/model_matrix.h"
#include "gfx/sprite_draw.h"
#include <libvu0.h>

#define GFX_DRAW_QUEUE_CAPACITY 0x200

#define GFX_QUEUE_FLAG_PASS4     0x04U
#define GFX_QUEUE_FLAG_ZYX_ORDER 0x08U
#define GFX_QUEUE_FLAG_PASS1     0x10U
#define GFX_QUEUE_FLAG_SPRITE    0x20U

typedef struct {
    s16 active;           /* 0x00 */
    u8 billboard;         /* 0x02 */
    u8 flags;             /* 0x03 */
    ModelInstance *model; /* 0x04 */
    u32 pad08;            /* 0x08 */
    s32 persist;          /* 0x0C */
    sceVu0FVECTOR pos;    /* 0x10 */
    sceVu0FVECTOR rot;    /* 0x20 */
    sceVu0FVECTOR scale;  /* 0x30 */
    sceVu0FVECTOR color;  /* 0x40 */
    u64 tex0;             /* 0x50 */
    u8 pad58[0x18];       /* 0x58 */
    f32 tex_uv[8];        /* 0x70 */
} GfxDrawQueueEntry;      /* 0x90 */

extern sceVu0FMATRIX gfx_zero_matrix;
extern sceVu0FMATRIX model_light_dir_matrix;
extern sceVu0FMATRIX entity_color_matrix;
extern u64 gfx_spr_cached_tex0;
extern f32 gfx_neg_zero;
extern s32 gfx_draw_queue_count;
extern GfxDrawQueueEntry *gfx_draw_queue_ptrs[GFX_DRAW_QUEUE_CAPACITY];
extern GfxDrawQueueEntry memory_work_buf_primary[];

extern void core_render_vu0_model_ctx2(ModelInstance *model, s32 pass_mode);
extern void core_propagate_part_matrix(ModelPartNode *part);
extern void core_draw_tex_sprite_ctx2(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
extern void gfx_draw_model_strips(ModelInstance *model, void *color);
extern void gfx_draw_model_strips_opaque(ModelInstance *model, void *color);
extern void gfx_set_gs_alpha(s32 a, s32 b, s32 c, s32 d, s32 fix, s32 context);
extern void gfx_set_gs_test(s32 ate, s32 atst, s32 aref, s32 afail, s32 date, s32 datm,
                            s32 zte, s32 ztst, s32 context);

void gfx_bind_linked_omd_part_matrices(ModelInstance *model);
void gfx_bind_sub_omd_part_matrices(ModelInstance *model);
void gfx_bind_alt_omd_part_matrices(ModelInstance *model);
void gfx_build_model_light_matrices(ModelInstance *model, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
void gfx_draw_interlaced_screen_quad(void);
void gfx_draw_letterbox_bars(s32 top_height, s32 bottom_height);
void gfx_render_scene_draw_queue(void);

#endif
