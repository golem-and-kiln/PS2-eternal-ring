/* Memory card save polling, VRAM TBP debug viewer, and VU0 SPR model strip renderer. */
#ifndef ER_CORE_MC_VRAM_MODEL_RENDER_H
#define ER_CORE_MC_VRAM_MODEL_RENDER_H

#include "common.h"
#include <stdio.h>
#include "gfx/model_matrix.h"
#include <libvu0.h>

#define MC_VRAM_RENDER_SPR_BASE 0x70000000
#define MC_VRAM_RENDER_SPR ((ModelRenderScratchpad *)MC_VRAM_RENDER_SPR_BASE)

typedef union {
    Uint128 qword;
    u32 words[4];
} ModelRenderQuad;

typedef union {
    Uint128 qword;
    s32 words[4];
} ModelRenderVec4i;

typedef struct {
    ModelRenderVec4i rgba; /* 0x00 */
    ModelRenderVec4i xyzf; /* 0x10 */
} ModelRenderGifVertex;    /* 0x20 */

typedef struct {
    u16 vert_count;  /* 0x00 */
    u16 pad_02[2];   /* 0x02 */
    u16 prim_flags;  /* 0x06 */
    u8 pad_08[0x18]; /* 0x08 */
} ModelRenderStripHeader; /* 0x20 */

typedef struct {
    u16 vert_index;  /* 0x00 */
    u16 norm_index;  /* 0x02 */
    u8 pad_04[0x1C]; /* 0x04 */
} ModelRenderStripVertex; /* 0x20 */

typedef struct {
    sceVu0FMATRIX mvp_mat;      /* 0x000 */
    sceVu0FMATRIX light_mat;    /* 0x040 */
    u32 pad_80[2];              /* 0x080 */
    s32 vert_count;             /* 0x088 */
    s32 norm_count;             /* 0x08C */
    ModelRenderQuad gif_tag;    /* 0x090 */
    u8 pad_A0[0x30];            /* 0x0A0 */
    u32 spr_cursor_addr;        /* 0x0D0 */
    ModelPartDef *cur_part_def; /* 0x0D4 */
    u8 *strip_ptr;              /* 0x0D8 */
    u8 *strip_cursor;           /* 0x0DC */
} ModelRenderScratchpad;

extern u16 pad_debug_report_held;
extern s32 debug_vram_tbp;
extern s32 display_context_state;
extern u32 spr_dma_buffers[2];
extern sceVu0FVECTOR model_default_vertex_color;
extern sceVu0FMATRIX model_light_dir_matrix;
extern sceVu0FMATRIX entity_color_matrix;
extern ModelRenderVec4i model_proj_vert_buf[];
extern ModelRenderVec4i model_lit_color_buf[];

extern void Sound_StepAndPollBgm(void);
extern void game_loop_a_set_spr_gif_tag(void);
extern void core_propagate_part_matrix(ModelPartNode *part);
extern void effect_draw_menu_cursor(s32 pos_x, s32 pos_y, s32 style);
s32 core_wait_mc_save_poll(void);
void core_debug_vram_tbp_viewer(void);
void core_render_model_spr_strips(ModelInstance *model, s32 build_instance_mat);

#endif
