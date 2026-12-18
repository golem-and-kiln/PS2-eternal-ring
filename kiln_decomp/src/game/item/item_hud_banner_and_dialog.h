/* Scripted dialog text renderer, quick-item/spell bar HUD, and banner message queue. */
#ifndef ER_ITEM_ITEM_HUD_BANNER_AND_DIALOG_H
#define ER_ITEM_ITEM_HUD_BANNER_AND_DIALOG_H

#include "common.h"

typedef struct {
    s32 timer;      /* 0x00 */
    s32 slot;       /* 0x04 */
    u8 pad_08[0x18]; /* 0x08 */
} ItemHudBannerQuickBar;

typedef struct {
    s32 active;     /* 0x00 */
    s32 timer;      /* 0x04 */
    s32 color_id;   /* 0x08 */
    s32 fade_step;  /* 0x0C */
    s32 fade_state; /* 0x10 */
    u8 pad_14[0x0C]; /* 0x14 */
    char text[0xE0]; /* 0x20 */
} ItemHudBannerSlot; /* 0x100 */

typedef struct {
    s32 state;          /* 0x00 */
    s32 count;          /* 0x04 */
    u16 sub_id;         /* 0x08 */
    u16 cmd_id;         /* 0x0A */
    s16 revealed_chars; /* 0x0C */
    u8 pad_0E[0x0A];    /* 0x0E */
    s16 alpha;          /* 0x18 */
    u8 pad_1A[0x26];    /* 0x1A */
    u32 tokens[0x100];  /* 0x40 */
} ItemHudScriptDispatch;

typedef struct {
    u8 pad_00[0x14];        /* 0x000 */
    s16 spell_charge_gauge; /* 0x014 */
    u8 pad_16[0x5C];        /* 0x016 */
    s8 spell_bar_trigger;   /* 0x072 */
    u8 pad_73[0x1EE];       /* 0x073 */
    u8 active_spell_slot;   /* 0x261 */
    u8 equipped_spells[10]; /* 0x262 */
    u16 stream_lock_flags;  /* 0x26C */
} ItemHudDialogGameWork;

typedef struct {
    u8 pad_00[0x40]; /* 0x00 */
    char name[0xC0]; /* 0x40 */
} ItemHudBannerSpellEntry; /* 0x100 */

extern u8 equipped_spell_slots[];
extern ItemHudBannerQuickBar item_quick_bar_state;
extern ItemHudBannerSlot item_banner_slots[0x20];
extern ItemHudScriptDispatch script_external_state;
extern u8 *item_font_glyph_buf;
extern s32 item_font_text_rgba[4];
extern ItemHudDialogGameWork game_work_state;
extern u32 game_frame_counter;
extern ItemHudBannerSpellEntry *spell_entry_table;

extern void Texture_SendTexFlush(void);
extern void gfx_set_gs_alpha(s32 mode_a, s32 mode_b, s32 mode_c, s32 mode_d, s32 mode_e, s32 mode_f);
extern void item_upload_icon_tex(s32 icon_id);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern void item_act_h_draw_text_fmt_d(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void item_act_h_upload_glyph_tex(void *glyph_data, void *clut_data, s32 flags);

void item_draw_dialog_script_text(s32 flags);
void item_hud_open_quick_item_bar(void);
void item_hud_draw_quick_item_bar(void);
void item_hud_push_banner_message(const char *text, s32 color_id);

#endif
