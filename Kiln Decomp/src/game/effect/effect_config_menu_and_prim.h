/* Config menu cursor, toggle badge, menu loop, and scratchpad GIF primitive helpers. */
#ifndef ER_EFFECT_EFFECT_CONFIG_MENU_AND_PRIM_H
#define ER_EFFECT_EFFECT_CONFIG_MENU_AND_PRIM_H

#include "common.h"
#include "eeregs.h"
#include "core/game.h"
#include "effect/effect_emit_a.h"
#include "input/pad.h"

#define EFFECT_MENU_SPR_WORK ((EffectMenuSprWork *)EE_SPR_BASE)

typedef struct {
    s32 start_x;  /* 0x00 */
    s32 start_y;  /* 0x04 */
    s32 end_x;    /* 0x08 */
    s32 end_y;    /* 0x0C */
    s32 cur_x;    /* 0x10 */
    s32 cur_y;    /* 0x14 */
    s32 step;     /* 0x18 */
    s32 duration; /* 0x1C */
} EffectMenuInterp;

typedef struct {
    s32 state;            /* 0x000 */
    s32 step;             /* 0x004 */
    s32 frame_count;      /* 0x008 */
    s32 result;           /* 0x00C */
    u8 pad_010[0x100];    /* 0x010 */
    s16 pending_slot;     /* 0x110 */
    u8 pad_112[0x02];     /* 0x112 */
    s16 input_locked;     /* 0x114 */
    u8 pad_116[0x40];     /* 0x116 */
} EffectMenuCursorWork;

typedef struct {
    u32 word0; /* 0x00 */
    u32 word1; /* 0x04 */
    u32 word2; /* 0x08 */
    u32 word3; /* 0x0C */
} EffectMenuSprGifTag;

typedef struct {
    s32 rgba[4]; /* 0x00 */
    s32 xyz[4];  /* 0x10 */
} EffectMenuFlatVertex;

typedef struct {
    u8 pad_00[0x90];              /* 0x00 */
    EffectMenuSprGifTag prim_tag; /* 0x90 */
    u8 pad_A0[0x40];              /* 0xA0 */
    u32 pkt_cursor;               /* 0xE0 */
} EffectMenuSprWork;

extern s32 display_context_state;
extern u32 spr_dma_buffers[2];
extern s32 effect_cursor_spin_frame;
extern EffectMenuCursorWork ring_menu_work;

extern void GifDma_SendSprChain(u32 addr, u32 qwc);
extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void item_draw_menu_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern s32 item_poll_menu_repeat_input(s32 repeat_interval);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern void effect_draw_textured_quad_uniform(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi);
extern void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
extern void item_act_g_interp_point(EffectMenuInterp *interp);
extern void item_act_g_play_cancel_sfx(s32 sfx_id);

void effect_draw_menu_toggle_badge(s32 active_row, s32 pos_x, s32 pos_y, s32 shade);
void effect_draw_menu_cursor(s32 pos_x, s32 pos_y, s32 use_depth);
void effect_open_config_menu(s32 menu_id, s32 initial_selected);
s32 effect_update_config_menu(s32 menu_id, s32 mode);
void effect_draw_shaded_tri_prim(s32 (*rgba)[4], s32 (*coords)[4], u32 tag_hi);
void effect_draw_translucent_rect(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);

#endif
