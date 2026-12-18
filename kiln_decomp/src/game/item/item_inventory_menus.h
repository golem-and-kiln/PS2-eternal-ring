/* Weapon equip, status detail, item, ring, and magic gem inventory menu handlers. */
#ifndef ER_ITEM_ITEM_INVENTORY_MENUS_H
#define ER_ITEM_ITEM_INVENTORY_MENUS_H

#include "common.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} ItemInvSplitWord;

typedef struct {
    u8 category; /* 0x00 */
    s8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} ItemInvListEntry;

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
} ItemInvListMenu;

typedef struct {
    u16 preview_stats[16];     /* 0x0000 */
    u8 pad_0020[0x0200];       /* 0x0020 */
    ItemInvListMenu list_menu; /* 0x0220 */
    char names[64][20];        /* 0x0240 */
    u8 pad_0740[0x0F00];       /* 0x0740 */
    u8 icon_ids[64];           /* 0x1640 */
    u8 pad_1680[0x00C0];       /* 0x1680 */
    u8 magic_ids[64];          /* 0x1740 */
} ItemInvMenuBuffer;

typedef struct {
    s32 state;              /* 0x000 */
    s32 step;               /* 0x004 */
    s32 frame_count;        /* 0x008 */
    s32 result;             /* 0x00C */
    s16 page_index;         /* 0x010 */
    u8 pad_012[0x7E];       /* 0x012 */
    s16 sub_state;          /* 0x090 */
    s16 selected_slot;      /* 0x092 */
    s16 pad_094[3];         /* 0x094 */
    s16 weapon_choice_open; /* 0x09A */
    s16 pending_cd_idx;     /* 0x09C */
    s16 preview_item_id;    /* 0x09E */
} ItemInvMenuWork;

typedef struct {
    u8 pad_000[0x020];  /* 0x000 */
    u16 elem_stats[8];  /* 0x020 */
    u8 pad_030[0x23E];  /* 0x030 */
    s16 quick_item_id;  /* 0x26E */
} ItemInvGameWork;

typedef struct {
    u8 pad_000[0x172];     /* 0x000 */
    u8 equipped_weapon_id; /* 0x172 */
} ItemInvRenderWork;

typedef struct {
    s16 item_action; /* 0x00 */
    u16 item_id;     /* 0x02 */
} ItemInvMenuStateWork;

typedef struct {
    u8 pad_00[0xB0]; /* 0x00 */
    f32 scale[3];    /* 0xB0 */
    u8 pad_BC[0x30]; /* 0xBC */
    s32 tex_param;   /* 0xEC */
} ItemInvModelInstance;

typedef struct {
    u8 pad_00[0x24];    /* 0x00 */
    s32 active_entry;   /* 0x24 */
    s32 sector_count;   /* 0x28 */
    s32 last_completed; /* 0x2C */
} ItemInvCdArchive;

typedef struct {
    u8 pad_00[0x10];  /* 0x00 */
    s16 attrib[7];    /* 0x10 */
    u8 pad_1E[0x22];  /* 0x1E */
    char name[0xC0];  /* 0x40 */
} ItemInvSpellEntry;

extern ItemInvCdArchive cd_archive_state;
extern u8 player_equipped_weapon_id;
extern ItemInvModelInstance stage_model_work;
extern ItemInvMenuStateWork menu_state_work_buf;
extern s32 item_use_choice_action;
extern s8 item_use_prompt_mode;
extern u8 *memory_stage_pool_base;
extern const char item_menu_label_items[];
extern const char item_menu_label_rings[];

extern ItemInvGameWork game_work_state;
extern ItemInvRenderWork player_render_work;
extern s8 ring_icon_flags[];
extern u8 *ring_info_table;
extern u8 *item_info_table;
extern u8 *magic_info_table;
extern ItemInvSpellEntry *spell_entry_table;
extern ItemInvMenuBuffer *ring_menu_buffer;
extern s32 ring_menu_entry_count;
extern ItemInvListEntry *ring_menu_list_entries;
extern ItemInvMenuWork ring_menu_work;
extern ItemInvSplitWord pad_buttons_held;
extern s32 pad_buttons_pressed;

extern void ring_draw_shaded_quad(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_menu_screen_frame(void);
extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_menu_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern void item_draw_status_summary_panel(s32 pos_x, s32 pos_y);
extern void item_draw_status_detail_panel(s32 pos_x, s32 pos_y);
extern void sound_draw_clock_header(s32 pos_x, s32 pos_y);
extern void sound_draw_element_stats(s32 pos_x, s32 pos_y, s32 width, s32 show_preview);
extern void effect_draw_menu_cursor(s32 pos_x, s32 pos_y, s32 mode);
extern void effect_open_config_menu(s32 menu_id, s32 selected);
extern s32 effect_update_config_menu(s32 menu_id, s32 mode);
extern void item_draw_catalog_entry_summary(s32 category, s32 item_id, s32 pos_x, s32 pos_y, s32 show_window);
extern s16 item_step_list_menu(ItemInvListMenu *menu);
extern void item_draw_elem_attrib_panel(s32 pos_x, s32 pos_y, const s16 *attrib);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
extern void libdev_recalc_player_elem_stats(void);
extern s32 save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);

extern void item_act_a_draw_item_icon(s32 kind, s32 button, s32 pos_x, s32 pos_y);
extern void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
extern void item_act_c_reset_list_menu(ItemInvListMenu *menu);
extern void item_act_g_play_cancel_sfx(s32 sfx_id);
extern void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void item_w28_i_draw_item_preview(s32 category, s32 item_id, s32 pos_x, s32 pos_y);
extern void item_w29_c_init_stage_model(ItemInvModelInstance *model, u8 *model_buf, s32 anim_slot);
extern void ring_build_magic_list(void);
extern void ring_build_owned_list(void);
extern void ring_clear_menu_selection(void);
extern void ring_format_accessory_name(void);
extern void ring_load_category_desc(s32 category, s32 item_id);
extern void sound_w47_e_build_item_list(void);
extern void sound_w49_a_build_ring_list(s32 mode);

void item_step_weapon_equip_menu(void);
void item_step_status_detail_menu(void);
void item_step_item_inventory_menu(void);
void item_step_ring_inventory_menu(void);
void item_step_mag_gem_inventory_menu(void);

#endif
