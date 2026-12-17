/* Small bitmap font renderer, dual-option label drawer, and player status/attribute UI panels. */
#ifndef ER_ITEM_ITEM_STATUS_PANEL_UI_H
#define ER_ITEM_ITEM_STATUS_PANEL_UI_H

#include "common.h"

typedef struct {
    s32 red;
    s32 green;
    s32 blue;
    s32 pad;
} ItemSmallFontColor;

typedef struct {
    s16 level;             /* 0x000 */
    u16 pad_02;            /* 0x002 */
    s16 cur_hp;            /* 0x004 */
    s16 max_hp;            /* 0x006 */
    s16 cur_mp;            /* 0x008 */
    s16 max_mp;            /* 0x00A */
    s32 exp;               /* 0x00C */
    u8 pad_10[0x08];       /* 0x010 */
    s32 next_exp;          /* 0x018 */
    u8 pad_1C[0x04];       /* 0x01C */
    s16 overall_attrib[7]; /* 0x020 */
    u8 pad_2E[0x02];       /* 0x02E */
    s16 base_attrib[7];    /* 0x030 */
    u8 pad_3E[0x234];      /* 0x03E */
    s16 status_flag_a;     /* 0x272 */
    s16 status_flag_b;     /* 0x274 */
    s16 status_flag_c;     /* 0x276 */
    s16 status_flag_d;     /* 0x278 */
} ItemStatusGameWork;

typedef struct {
    u8 pad_000[0x172];   /* 0x000 */
    u8 equipped_ring_id; /* 0x172 */
} ItemStatusRenderWork;

typedef struct {
    u8 pad_00[0x0C];  /* 0x00 */
    s16 attrib[7];    /* 0x0C */
    u8 pad_1A[0x22];  /* 0x1A */
    char name[0xC4];  /* 0x3C */
} ItemStatusRingEntry; /* 0x100 */

typedef struct {
    u8 pad_00[0x10];   /* 0x00 */
    s16 attrib[7];     /* 0x10 */
    u8 pad_1E[0x22];   /* 0x1E */
    char name[0xC0];   /* 0x40 */
} ItemStatusSpellEntry; /* 0x100 */

extern u8 equipped_spell_slots[];
extern const u8 item_small_font_char_map[0x40];
extern const ItemSmallFontColor item_small_font_palette[];
extern const f32 item_small_font_uv_steps[8];
extern const char item_status_elem_labels[8][16];
extern const char item_status_label_level_narrow[];
extern const char item_status_fmt_level_two[];
extern const char item_status_label_hp[];
extern const char item_status_label_mp[];
extern const char item_status_label_exp[];
extern const char item_status_label_next[];
extern const char sound_fmt_stat_val[];
extern const char item_status_fmt_max_stat[];
extern const char item_status_fmt_seven_digits[];
extern const char item_status_label_level[];

extern ItemStatusGameWork game_work_state;
extern ItemStatusRenderWork player_render_work;
extern u8 *ring_info_table;
extern u8 *spell_entry_table;

extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void Texture_SendTexFlush(void);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern s32 item_get_ring_category(s32 ring_id);
extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_act_a_draw_category_label(s32 tex_offset, s32 pos_x, s32 pos_y);
extern void item_act_b_draw_element_badge(s32 elem_idx, s32 pos_x, s32 pos_y);
extern s32 item_act_b_get_stat_color(s32 value);
extern void effect_draw_small_badge_tile(s32 pos_x, s32 pos_y, s32 mode, s32 icon_idx, s32 alpha);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
// match: item_act_h_draw_text_fmt_b formats "\x02%s" using only its third argument (the string pointer)
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text);
extern void item_act_h_draw_text_fmt_c(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void sound_w49_i_draw_hline(s32 pos_x, s32 pos_y, s32 width, s32 alpha);

void item_draw_small_font_text(s32 pos_x, s32 pos_y, const char *text, s32 color_idx, s32 scale);
void item_draw_dual_option_labels(s32 pos_x, s32 pos_y, s32 shade_a, s32 shade_b);
void item_draw_status_summary_panel(s32 pos_x, s32 pos_y);
void item_draw_status_detail_panel(s32 pos_x, s32 pos_y);

#endif
