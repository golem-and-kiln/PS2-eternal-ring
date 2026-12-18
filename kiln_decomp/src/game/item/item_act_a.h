/* Item menu tier lookup, icon/label drawing, and cursor target helpers. */
#ifndef ER_ITEM_ITEM_ACT_A_H
#define ER_ITEM_ITEM_ACT_A_H

#include "common.h"

typedef struct {
    s32 start_x;   /* 0x00 */
    s32 start_y;   /* 0x04 */
    s32 target_x;  /* 0x08 */
    s32 target_y;  /* 0x0C */
    s32 cur_x;     /* 0x10 */
    s32 cur_y;     /* 0x14 */
    s32 step;      /* 0x18 */
    s32 duration;  /* 0x1C */
} ItemActACursorInterp;

typedef struct {
    u8 pad_00[0x08];
    s16 pos_x;
    s16 pos_y;
    u8 pad_0C[0x2BC];
} ItemActAMenuSlot;

extern ItemActAMenuSlot effect_config_menus[];
extern s32 item_cursor_pos_x;
extern s32 item_cursor_pos_y;
extern ItemActACursorInterp item_cursor_interp;

extern void gfx_set_gs_alpha(s32 param0, s32 param1, s32 param2, s32 param3, s32 param4, s32 param5);
extern void ring_upload_menu_texture(s32 tex_id, s32 param1, s32 param2);
extern void effect_emit_a_draw_element_icon(s32 mode, s32 pos_x, s32 pos_y, s32 width, s32 height);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 *pos, u64 tex0, f32 *tex_uv, s32 prim_z, s32 count);

s32 item_act_a_get_item_tier(s32 item_id);
void item_act_a_draw_window_title(s32 pos_x, s32 pos_y);
void item_act_a_draw_category_label(s32 tex_offset, s32 pos_x, s32 pos_y);
void item_act_a_draw_all_category_icons(s32 pos_x, s32 pos_y);
void item_act_a_draw_category_icon(s32 tex_offset, s32 pos_x, s32 pos_y);
void item_act_a_draw_item_icon(s32 mode, s32 icon_idx, s32 pos_x, s32 pos_y);
void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
void item_act_a_move_cursor_to_slot(s32 slot_idx, s32 row_idx, s32 duration);

#endif
