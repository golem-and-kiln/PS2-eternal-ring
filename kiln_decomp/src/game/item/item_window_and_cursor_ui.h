/* Menu window border, horizontal bar, and animated cursor sprite UI helpers. */
#ifndef ER_ITEM_ITEM_WINDOW_AND_CURSOR_UI_H
#define ER_ITEM_ITEM_WINDOW_AND_CURSOR_UI_H

#include "common.h"

typedef struct {
    s32 start_x;  /* 0x00 */
    s32 start_y;  /* 0x04 */
    s32 end_x;    /* 0x08 */
    s32 end_y;    /* 0x0C */
    s32 cur_x;    /* 0x10 */
    s32 cur_y;    /* 0x14 */
    s32 step;     /* 0x18 */
    s32 duration; /* 0x1C */
} ItemWindowCursorInterp;

extern s32 item_cursor_pos_x;
extern s32 item_cursor_pos_y;
extern s32 item_cursor_target_x;
extern s32 item_cursor_target_y;
extern s32 item_ring_craft_frame_count;
extern ItemWindowCursorInterp item_cursor_interp;

extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void ring_draw_shaded_quad(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern void item_act_g_interp_point(ItemWindowCursorInterp *interp);

void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
void item_update_and_draw_cursor(void);
void item_draw_menu_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
void item_draw_gem_slot_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);

#endif
