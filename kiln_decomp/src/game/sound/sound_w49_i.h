/* Horizontal UI border line drawing helper. */
#ifndef ER_SOUND_SOUND_W49_I_H
#define ER_SOUND_SOUND_W49_I_H

#include "common.h"

extern void gfx_set_gs_alpha(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);

void sound_w49_i_draw_hline(s32 pos_x, s32 pos_y, s32 width, s32 alpha);

#endif
