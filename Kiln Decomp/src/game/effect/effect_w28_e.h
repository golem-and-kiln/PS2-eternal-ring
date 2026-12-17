/* Quick-item icon drawing helper. */
#ifndef ER_EFFECT_EFFECT_W28_E_H
#define ER_EFFECT_EFFECT_W28_E_H

#include "common.h"

extern void Texture_SendTexFlush(void);
extern void gfx_set_gs_alpha(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void item_upload_icon_tex(s32 tex_id, s32 mode);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);

void effect_w28_e_draw_item_icon(s32 icon_id, s32 pos_x, s32 pos_y, s32 shade, s32 alpha, s32 mode);

#endif
