/* Element icon rendering, menu close, and effect no-op helpers. */
#ifndef ER_EFFECT_EFFECT_EMIT_A_H
#define ER_EFFECT_EFFECT_EMIT_A_H

#include "common.h"

typedef struct {
    s8 item_count;        /* 0x000 */
    s8 open_frames;       /* 0x001 */
    s16 width;            /* 0x002 */
    s16 start_x;          /* 0x004 */
    s16 start_y;          /* 0x006 */
    s16 target_x;         /* 0x008 */
    s16 target_y;         /* 0x00A */
    s32 flags;            /* 0x00C */
    s8 labels[8][0x50];   /* 0x010 */
    s32 state;            /* 0x290 */
    s16 cur_x[8];         /* 0x294 */
    s16 cur_y[8];         /* 0x2A4 */
    s32 timer;            /* 0x2B4 */
    s32 selected;         /* 0x2B8 */
    s32 close_req;        /* 0x2BC */
    s8 sfx_ids[8];        /* 0x2C0 */
} EffectEmitAConfigMenu;

extern EffectEmitAConfigMenu effect_config_menus[];
extern void gfx_set_gs_alpha(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);

void effect_emit_a_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 shade, s32 alpha);
void effect_emit_a_noop(void);
void effect_emit_a_close_menu(s32 menu_id);

#endif
