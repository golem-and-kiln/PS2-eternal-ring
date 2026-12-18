/* Scrollable list menu, ring meter bar, ring detail panel, and element attribute row UI. */
#ifndef ER_ITEM_ITEM_LIST_AND_DETAIL_UI_H
#define ER_ITEM_ITEM_LIST_AND_DETAIL_UI_H

#include "common.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} ItemListDetailSplitWord;

typedef struct {
    u8 category; /* 0x00 */
    s8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} ItemListDetailListEntry;

typedef struct {
    u32 flags;                  /* 0x0000 */
    s16 step;                   /* 0x0004 */
    s16 state;                  /* 0x0006 */
    s16 pos_x;                  /* 0x0008 */
    s16 pos_y;                  /* 0x000A */
    s16 width;                  /* 0x000C */
    s16 height;                 /* 0x000E */
    s16 page_rows;              /* 0x0010 */
    s16 item_count;             /* 0x0012 */
    s16 selected;               /* 0x0014 */
    s16 prev_selected;          /* 0x0016 */
    s16 scroll;                 /* 0x0018 */
    s16 icon_id;                /* 0x001A */
    s32 result;                 /* 0x001C */
    char names[64][20];         /* 0x0020 */
    u8 pad_0520[0x0F00];        /* 0x0520 */
    s8 item_values[64];         /* 0x1420 */
    u8 pad_1460[0x00C0];        /* 0x1460 */
    s8 item_icons[64];          /* 0x1520 */
    u8 pad_1560[0x00C0];        /* 0x1560 */
    s8 selected_qtys[64];       /* 0x1620 */
    u8 pad_1660[0x0040];        /* 0x1660 */
    s8 item_costs[64];          /* 0x16A0 */
    s8 entry_types[64];         /* 0x16E0 */
    s8 categories[64];          /* 0x1720 */
} ItemListDetailMenu;

typedef struct {
    s16 preview_stats[8]; /* 0x0000 */
    s16 bonus_stats[8];   /* 0x0010 */
} ItemListDetailMenuBuffer;

typedef struct {
    u8 pad_00[0x0C];   /* 0x00 */
    u8 *magic_tex_buf; /* 0x0C */
} ItemListDetailTexState;

typedef struct {
    u8 pad_000[0x012]; /* 0x000 */
    s16 sub_menu_a;    /* 0x012 */
    u8 pad_014[0x07E]; /* 0x014 */
    s16 selected_slot; /* 0x092 */
} ItemListDetailMenuWork;

typedef struct {
    u8 pad_00[0x30];         /* 0x00 */
    s16 base_elem_levels[8]; /* 0x30 */
} ItemListDetailGameWork;

typedef struct {
    u8 pad_000[0x172];   /* 0x000 */
    u8 equipped_ring_id; /* 0x172 */
} ItemListDetailRenderWork;

typedef struct {
    u8 pad_00[0x02];   /* 0x00 */
    s16 mp_cost;       /* 0x02 */
    u8 pad_04[0x02];   /* 0x04 */
    s8 no_mp_cost;     /* 0x06 */
    u8 pad_07[0x09];   /* 0x07 */
    s16 attrib[7];     /* 0x10 */
    u8 pad_1E[0x22];   /* 0x1E */
    char name[0x18];   /* 0x40 */
    char desc[0xA8];   /* 0x58 */
} ItemListDetailSpellEntry; /* 0x100 */

typedef struct {
    u8 pad_00;       /* 0x00 */
    s8 level;        /* 0x01 */
    u8 pad_02[0x7E]; /* 0x02 */
} ItemListDetailMagicEntry; /* 0x80 */

extern u8 equipped_spell_slots[];
extern const char item_ring_ability_labels[][0x14];
extern s8 item_magic_level_labels[][8];
extern const char item_catalog_digit_table[16][4];
extern const char sound_fmt_stat_val[];
extern const char item_detail_fmt_name[];
extern const char item_detail_fmt_dim_name[];
extern const char item_detail_label_name[];
extern const char item_detail_label_type[];
extern const char item_detail_fmt_digit[];
extern const char item_detail_label_main[];
extern const char item_detail_label_attrib[];
extern const char item_detail_label_value[];
extern const char item_detail_fmt_desc[];
extern s32 item_shop_gems_owned;
extern s32 item_shop_gems_needed;
extern s32 item_shop_gems_selected;
extern ItemListDetailGameWork game_work_state;
extern ItemListDetailMagicEntry *magic_info_table;
extern ItemListDetailSplitWord pad_buttons_held;
extern s32 pad_buttons_pressed;
extern ItemListDetailRenderWork player_render_work;
extern ItemListDetailMenuBuffer *ring_menu_buffer;
extern ItemListDetailListEntry *ring_menu_list_entries;
extern ItemListDetailMenuWork ring_menu_work;
extern ItemListDetailTexState *item_tex_state;
extern ItemListDetailSpellEntry *spell_entry_table;

extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern s32 item_get_ring_category(s32 ring_id);
extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_small_font_text(s32 pos_x, s32 pos_y, const char *text, s32 color_idx, s32 scale);
extern void effect_draw_wide_badge_tile(s32 pos_x, s32 pos_y, s32 tex_id, s32 tile_idx, s32 shade);
extern void item_draw_scroll_arrow(s32 pos_x, s32 pos_y, s32 is_down);
extern void item_calc_gem_cost_needed(void);
extern void item_calc_gem_selected_count(void);
extern s32 item_poll_menu_repeat_input(s32 repeat_interval);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern void effect_draw_solid_rect(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 color, s32 alpha);
extern void libdev_get_spell_elem_bonuses(s32 spell_id, s16 *out_bonuses);
extern void libdev_get_ring_elem_bonuses(s32 ring_id, s16 *out_bonuses);
extern void effect_emit_a_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 shade, s32 alpha);
extern void item_act_a_draw_category_icon(s32 tex_offset, s32 pos_x, s32 pos_y);
extern s32 item_act_a_get_item_tier(s32 item_id);
extern void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
extern void item_act_b_draw_element_badge(s32 elem_idx, s32 pos_x, s32 pos_y);
extern s32 item_act_b_get_stat_color(s32 value);
extern void item_act_g_play_cancel_sfx(s32 sfx_id);
extern s32 item_act_g_poll_cd_read(void);
extern void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void ring_upload_256x64_texture(s32 tex_vram, void *tex_data);

s16 item_step_list_menu(ItemListDetailMenu *menu);
void item_draw_ring_meter_bar(s32 mode, s32 pos_x, s32 pos_y, s32 value);
void item_draw_ring_detail_panel(s32 ring_id, s32 pos_x, s32 pos_y);
void item_draw_elem_attrib_panel(s32 pos_x, s32 pos_y, const s16 *attrib);

#endif
