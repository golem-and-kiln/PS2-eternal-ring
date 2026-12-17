/* Menu help overlay, catalog entry summary panel, scroll arrow indicator, and gem cost tallies. */
#ifndef ER_ITEM_ITEM_CATALOG_AND_HELP_UI_H
#define ER_ITEM_ITEM_CATALOG_AND_HELP_UI_H

#include "common.h"
#include "core/game.h"

typedef struct {
    s32 start_x;  /* 0x00 */
    s32 start_y;  /* 0x04 */
    s32 end_x;    /* 0x08 */
    s32 end_y;    /* 0x0C */
    s32 cur_x;    /* 0x10 */
    s32 cur_y;    /* 0x14 */
    s32 step;     /* 0x18 */
    s32 duration; /* 0x1C */
} ItemCatalogInterp;

typedef struct {
    u8 pad_000[0x008];   /* 0x000 */
    s32 frame_count;     /* 0x008 */
    u8 pad_00C[0x104];   /* 0x00C */
    s16 pending_slot;    /* 0x110 */
    s16 overlay_timer;   /* 0x112 */
    s16 help_state;      /* 0x114 */
    s16 help_timer;      /* 0x116 */
    u8 pad_118[0x03C];   /* 0x118 */
} ItemCatalogMenuWork;   /* 0x154 */

typedef struct {
    u8 pad_0000[0x0232]; /* 0x0000 */
    s16 menu_item_count; /* 0x0232 */
    u8 pad_0234[0x160C]; /* 0x0234 */
    s8 flags[64];        /* 0x1840 */
    u8 pad_1880[0x0040]; /* 0x1880 */
    s8 item_costs[64];   /* 0x18C0 */
    u8 pad_1900[0x0900]; /* 0x1900 */
    u8 desc_buf[0x8000]; /* 0x2200 */
} ItemCatalogMenuBuffer;

typedef struct {
    u8 pad_00[0x04];     /* 0x00 */
    char name[0x14];     /* 0x04 */
    char desc[0x68];     /* 0x18 */
} ItemCatalogItemEntry;  /* 0x80 */

typedef struct {
    u8 pad_00[0x02];     /* 0x00 */
    s16 mp_cost;         /* 0x02 */
    u8 pad_04[0x02];     /* 0x04 */
    s8 no_mp_cost;       /* 0x06 */
    u8 pad_07[0x39];     /* 0x07 */
    char name[0x18];     /* 0x40 */
    char desc[0xA8];     /* 0x58 */
} ItemCatalogSpellEntry; /* 0x100 */

typedef struct {
    u8 pad_00;           /* 0x00 */
    s8 level;            /* 0x01 */
    u8 pad_02[0x02];     /* 0x02 */
    char name[0x7C];     /* 0x04 */
} ItemCatalogMagicEntry; /* 0x80 */

typedef struct {
    u8 pad_00[0x3C];     /* 0x00 */
    char name[0x14];     /* 0x3C */
    char desc[0xB0];     /* 0x50 */
} ItemCatalogRingEntry;  /* 0x100 */

extern ItemCatalogMenuWork ring_menu_work;
extern ItemCatalogMenuBuffer *ring_menu_buffer;
extern ItemCatalogItemEntry *item_info_table;
extern ItemCatalogSpellEntry *spell_entry_table;
extern ItemCatalogMagicEntry *magic_info_table;
extern ItemCatalogRingEntry *ring_info_table;
extern s32 item_shop_gems_needed;
extern s32 item_shop_gems_selected;
extern const char item_help_title_controls[];
extern const char item_help_title_status[];
extern const char item_help_body_placeholder[];
extern const char item_catalog_digit_table[16][4];

extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void ring_draw_shaded_quad(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern s32 item_act_g_poll_cd_read(void);
extern void item_act_g_interp_point(ItemCatalogInterp *interp);
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void item_act_h_draw_text_fmt_c(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void ring_upload_64x64_texture(s32 tex_vram, void *tex_data);

void item_update_menu_help_overlay(void);
void item_draw_catalog_entry_summary(s32 category, s32 item_id, s32 pos_x, s32 pos_y, s32 show_window);
void item_draw_scroll_arrow(s32 pos_x, s32 pos_y, s32 is_down);
void item_calc_gem_cost_needed(void);
void item_calc_gem_selected_count(void);

#endif
