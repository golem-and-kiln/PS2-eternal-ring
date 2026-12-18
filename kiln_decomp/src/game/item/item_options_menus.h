/* Weapon inventory, options, sound settings, and controller configuration menu handlers. */
#ifndef ER_ITEM_ITEM_OPTIONS_MENUS_H
#define ER_ITEM_ITEM_OPTIONS_MENUS_H

#include "common.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} ItemOptionsSplitWord;

typedef struct {
    u8 category; /* 0x00 */
    s8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} ItemOptionsListEntry;

typedef struct {
    u32 flags;         /* 0x00 */
    s16 step;          /* 0x04 */
    s16 state;         /* 0x06 */
    s16 pos_x;         /* 0x08 */
    s16 pos_y;         /* 0x0A */
    s16 width;         /* 0x0C */
    s16 height;        /* 0x0E */
    s16 page_rows;     /* 0x10 */
    s16 item_count;    /* 0x12 */
    s16 selected;      /* 0x14 */
    s16 prev_selected; /* 0x16 */
    s16 scroll;        /* 0x18 */
    s16 icon_id;       /* 0x1A */
    s32 result;        /* 0x1C */
} ItemOptionsListMenu;

typedef struct {
    u8 pad_0000[0x0220];          /* 0x0000 */
    ItemOptionsListMenu list_menu; /* 0x0220 */
    char names[64][20];           /* 0x0240 */
    u8 pad_0740[0x0F00];          /* 0x0740 */
    u8 icon_ids[64];              /* 0x1640 */
    u8 pad_1680[0x00C0];          /* 0x1680 */
    u8 magic_ids[64];             /* 0x1740 */
} ItemOptionsMenuBuffer;

typedef struct {
    s32 state;           /* 0x000 */
    s32 step;            /* 0x004 */
    s32 frame_count;     /* 0x008 */
    u8 pad_00C[0x084];   /* 0x00C */
    s16 sub_state;       /* 0x090 */
    s16 detail_open;     /* 0x092 */
    s16 pad_094[5];      /* 0x094 */
    s16 preview_item_id; /* 0x09E */
} ItemOptionsMenuWork;

typedef struct {
    u8 pad_00[0x1C];       /* 0x00 */
    u8 sound_volumes[2];   /* 0x1C */
    u8 sound_mono;         /* 0x1E */
    u8 ctrl_type;          /* 0x1F */
    u8 pad_20[0x50];       /* 0x20 */
    s8 walk_effect;        /* 0x70 */
    s8 rumble_enabled;     /* 0x71 */
    s8 ring_display;       /* 0x72 */
    s8 pressure_mode;      /* 0x73 */
    s8 analog_sensitivity; /* 0x74 */
    s8 gauge_visibility;   /* 0x75 */
} ItemOptionsGameWork;

typedef struct {
    u8 pad_00[0x0C];  /* 0x00 */
    s16 attrib[7];    /* 0x0C */
    u8 pad_1A[0x22];  /* 0x1A */
    char name[0xC4];  /* 0x3C */
} ItemOptionsRingEntry; /* 0x100 */

extern const char item_ctrl_type_names[][0x40];
extern const char sound_stat_arrow_glyph[];
extern const char item_menu_label_weapons[];
extern const char item_menu_label_options[];
extern const char item_fmt_gauge_visibility[];
extern const char item_arrow_glyph_left[];

extern ItemOptionsGameWork game_work_state;
extern ItemOptionsSplitWord pad_buttons_held;
extern s32 pad_buttons_pressed;
extern ItemOptionsRingEntry *ring_info_table;
extern ItemOptionsMenuBuffer *ring_menu_buffer;
extern s32 ring_menu_entry_count;
extern ItemOptionsListEntry *ring_menu_list_entries;
extern ItemOptionsMenuWork ring_menu_work;

extern void SoundDriver_SetMono(void);
extern void SoundDriver_SetStereo(void);
extern void game_loop_c_set_render_masks(void);
extern void item_apply_bgm_fade_volume(void);
extern void ring_draw_shaded_quad(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_menu_screen_frame(void);
extern void item_draw_ring_level_gauge(s32 level, s32 pos_x, s32 pos_y, s32 alpha);
extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_menu_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern void item_draw_gem_slot_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern void item_draw_small_font_text(s32 pos_x, s32 pos_y, const char *text, s32 color_idx, s32 scale);
extern void item_draw_dual_option_labels(s32 pos_x, s32 pos_y, s32 shade_a, s32 shade_b);
extern void effect_draw_menu_toggle_badge(s32 is_off, s32 pos_x, s32 pos_y, s32 shade);
extern void item_draw_catalog_entry_summary(s32 category, s32 item_id, s32 pos_x, s32 pos_y, s32 show_window);
extern s16 item_step_list_menu(ItemOptionsListMenu *menu);
extern void item_draw_ring_meter_bar(s32 bar_idx, s32 pos_x, s32 pos_y, s32 value);
extern void item_draw_elem_attrib_panel(s32 pos_x, s32 pos_y, const s16 *attrib);
extern void item_draw_magic_preview(s32 magic_id);
extern s32 item_poll_menu_repeat_input(s32 repeat_interval);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);

extern void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
extern void item_act_c_reset_list_menu(ItemOptionsListMenu *menu);
extern void item_act_g_play_cancel_sfx(s32 sfx_id);
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text);
extern void ring_clear_menu_selection(void);
extern void ring_load_category_desc(s32 category, s32 item_id);
extern void ring_load_magic_desc(s32 magic_id);
extern void sound_w49_a_build_ring_list(s32 mode);

void item_step_weapon_inventory_menu(void);
void item_step_options_menu(void);
void item_step_sound_settings_menu(void);
void item_step_controller_config_menu(void);

#endif
