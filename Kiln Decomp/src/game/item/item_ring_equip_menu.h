/* Ring catalog encyclopedia, equip root menu, hand select, and slot assignment helpers. */
#ifndef ER_ITEM_ITEM_RING_EQUIP_MENU_H
#define ER_ITEM_ITEM_RING_EQUIP_MENU_H

#include "common.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} ItemRingEquipSplitWord;

typedef struct {
    u8 category; /* 0x00 */
    s8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} ItemRingEquipListEntry;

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
} ItemRingEquipListMenu;

typedef struct {
    u16 preview_stats[16];            /* 0x0000 */
    ItemRingEquipListEntry list[128]; /* 0x0020 */
    ItemRingEquipListMenu list_menu;  /* 0x0220 */
    char names[64][20];               /* 0x0240 */
    u8 pad_0740[0x0F00];              /* 0x0740 */
    u8 icon_ids[64];                  /* 0x1640 */
} ItemRingEquipMenuBuffer;

typedef struct {
    s32 state;            /* 0x00 */
    s16 step;             /* 0x04 */
    s16 slot_state;       /* 0x06 */
    s32 frame_count;      /* 0x08 */
    u8 *magic_tex_buf;    /* 0x0C */
    s16 cursor_slot;      /* 0x10 */
    s16 desc_loaded;      /* 0x12 */
    s16 selected_ring_id; /* 0x14 */
    s16 sub_anim_step;    /* 0x16 */
    s16 pad_18;           /* 0x18 */
    s16 detail_state;     /* 0x1A */
    s16 detail_ring_id;   /* 0x1C */
    s16 input_cooldown;   /* 0x1E */
} ItemRingEquipTexState;

typedef struct {
    s32 state;           /* 0x000 */
    s32 step;            /* 0x004 */
    s32 frame_count;     /* 0x008 */
    s32 result;          /* 0x00C */
    s16 page_index;      /* 0x010 */
    s16 sub_menu_a;      /* 0x012 */
    s16 sub_menu_c;      /* 0x014 */
    s16 sub_menu_b;      /* 0x016 */
    u8 pad_018[0x78];    /* 0x018 */
    s16 sub_state;       /* 0x090 */
    s16 selected_slot;   /* 0x092 */
    s16 pad_094[4];      /* 0x094 */
    s16 pending_cd_idx;  /* 0x09C */
    s16 preview_ring_id; /* 0x09E */
    s16 pad_0A0[56];     /* 0x0A0 */
} ItemRingEquipMenuWork;

typedef struct {
    s8 item_count;      /* 0x000 */
    s8 open_frames;     /* 0x001 */
    s16 width;          /* 0x002 */
    s16 start_x;        /* 0x004 */
    s16 start_y;        /* 0x006 */
    s16 target_x;       /* 0x008 */
    s16 target_y;       /* 0x00A */
    s32 flags;          /* 0x00C */
    char labels[8][0x50]; /* 0x010 */
    u8 pad_290[0x38];   /* 0x290 */
} ItemRingEquipConfigMenu;

typedef struct {
    u8 pad_00[0x14];             /* 0x000 */
    s16 charge_gauge;            /* 0x014 */
    u8 pad_16[0x0A];             /* 0x016 */
    u16 elem_stats[8];           /* 0x020 */
    u8 pad_30[0x30];             /* 0x030 */
    u32 ring_discovered_mask[4]; /* 0x060 */
    u8 pad_70[0x1F0];            /* 0x070 */
    u8 equipped_mag_count;       /* 0x260 */
    u8 active_mag_slot;          /* 0x261 */
    u8 equipped_rings[10];       /* 0x262 */
} ItemRingEquipGameWork;

typedef struct {
    u8 pad_00[0x24];    /* 0x00 */
    s32 active_entry;   /* 0x24 */
    s32 sector_count;   /* 0x28 */
    s32 last_completed; /* 0x2C */
} ItemRingEquipCdArchive;

typedef struct {
    u8 magic_id;      /* 0x00 */
    u8 pad_01;        /* 0x01 */
    s16 mp_cost;      /* 0x02 */
    u8 pad_04[2];     /* 0x04 */
    s8 no_mp_cost;    /* 0x06 */
    s8 has_magic_tex; /* 0x07 */
    u8 pad_08[0x38];  /* 0x08 */
    char name[0xC0];  /* 0x40 */
} ItemRingEquipSpellEntry;

extern ItemRingEquipCdArchive cd_archive_state;
extern u32 ring_owned_bitmask[];
extern u32 item_ring_owned_mask[];
extern ItemRingEquipConfigMenu effect_config_menus[];
extern ItemRingEquipGameWork game_work_state;
extern ItemRingEquipTexState *item_tex_state;
extern ItemRingEquipSplitWord pad_buttons_held;
extern s32 pad_buttons_pressed;
extern s8 ring_owned_counts[];
extern ItemRingEquipMenuBuffer *ring_menu_buffer;
extern s32 ring_menu_entry_count;
extern ItemRingEquipListEntry *ring_menu_list_entries;
extern ItemRingEquipMenuWork ring_menu_work;
extern ItemRingEquipSpellEntry *spell_entry_table;
extern void *stage_asset_buf_a;

extern void gfx_cache_texture_table_slot(void *base, s32 slot);
extern void ring_build_filtered_list(s32 category_filter, s32 equip_filter);
extern void ring_update_equipped_names(void);
extern void item_draw_menu_screen_frame(void);
extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_menu_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern void item_draw_status_summary_panel(s32 pos_x, s32 pos_y);
extern void sound_draw_clock_header(s32 pos_x, s32 pos_y);
extern void sound_draw_element_stats(s32 pos_x, s32 pos_y, s32 width, s32 show_preview);
extern void effect_draw_menu_cursor(s32 pos_x, s32 pos_y, s32 mode);
extern void effect_open_config_menu(s32 menu_id, s32 selected);
extern s32 effect_update_config_menu(s32 menu_id, s32 mode);
extern void item_draw_catalog_entry_summary(s32 category, s32 item_id, s32 pos_x, s32 pos_y, s32 show_window);
extern s16 item_step_list_menu(ItemRingEquipListMenu *menu);
extern void item_draw_ring_detail_panel(s32 ring_id, s32 pos_x, s32 pos_y);
extern s32 item_poll_menu_repeat_input(s32 repeat_interval);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
extern void libdev_recalc_player_elem_stats(void);
extern void save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);

extern void effect_emit_a_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 shade, s32 alpha);
extern void effect_emit_a_noop(void);
extern void effect_emit_a_close_menu(s32 menu_id);
extern void effect_w28_e_draw_item_icon(s32 icon_id, s32 pos_x, s32 pos_y, s32 shade, s32 alpha, s32 mode);
extern void item_act_a_draw_all_category_icons(s32 pos_x, s32 pos_y);
extern void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
extern void item_act_a_move_cursor_to_slot(s32 slot_idx, s32 row_idx, s32 duration);
extern void item_act_c_reset_list_menu(ItemRingEquipListMenu *menu);
extern void item_act_c_clear_ring_slots(void);
extern void item_act_g_play_cancel_sfx(s32 sfx_id);
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text);
extern void item_w28_i_draw_item_preview(s32 category, s32 item_id, s32 pos_x, s32 pos_y);
extern void ring_clear_menu_selection(void);
extern void ring_format_accessory_name(void);
extern void ring_load_category_desc(s32 category, s32 item_id);
extern void ring_load_ring_desc(s32 ring_id, void *dst);

void item_step_ring_catalog_menu(void);
void item_step_equip_root_menu(void);
void item_step_ring_hand_menu(void);
void item_step_ring_slot_menu(void);

#endif
