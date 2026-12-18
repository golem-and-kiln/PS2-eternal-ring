/* Element badge and stat color helpers. */
#ifndef ER_ITEM_ITEM_ACT_B_H
#define ER_ITEM_ITEM_ACT_B_H

#include "common.h"

extern void gfx_set_gs_alpha(s32 param0, s32 param1, s32 param2, s32 param3, s32 param4, s32 param5);
extern void ring_upload_menu_texture(s32 tex_id, s32 param1, s32 param2);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 *pos, u64 tex0, f32 *tex_uv, s32 prim_z, s32 count);

void item_act_b_draw_element_badge(s32 elem_idx, s32 pos_x, s32 pos_y);
s32 item_act_b_get_stat_color(s32 value);

#endif
