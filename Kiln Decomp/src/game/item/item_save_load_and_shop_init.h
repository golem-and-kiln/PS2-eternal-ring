/* Memory card save/load menu handlers and gem shop menu initialization. */
#ifndef ER_ITEM_ITEM_SAVE_LOAD_AND_SHOP_INIT_H
#define ER_ITEM_ITEM_SAVE_LOAD_AND_SHOP_INIT_H

#include "common.h"

typedef struct {
    u8 pad_00[0x2C];    /* 0x00 */
    s32 last_completed; /* 0x2C */
} ItemSaveShopCdArchive;

typedef struct {
    u8 category; /* 0x00 */
    u8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} ItemSaveShopListEntry;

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
} ItemSaveShopListMenu;

typedef struct {
    u8 pad_0000[0x20];                    /* 0x0000 */
    ItemSaveShopListEntry list_items[128]; /* 0x0020 */
    ItemSaveShopListMenu list_menu;       /* 0x0220 */
    u8 pad_0240[0x9FC0];                  /* 0x0240 */
} ItemSaveShopMenuBuffer;                 /* 0xA200 */

typedef struct {
    u8 pad_00[0x30]; /* 0x00 */
    s32 slot_timer;  /* 0x30 */
    u8 active;       /* 0x34 */
    u8 pad_35[0x4B]; /* 0x35 */
} ItemSaveShopGemSlot;

typedef struct {
    s32 state;         /* 0x00 */
    s16 step;          /* 0x04 */
    s16 slot_state;    /* 0x06 */
    s32 frame_count;   /* 0x08 */
    u8 pad_0C[0x24];   /* 0x0C */
    s32 upload_active; /* 0x30 */
    s32 fade_alpha;    /* 0x34 */
} ItemSaveShopTexState;

typedef struct {
    s32 state;          /* 0x000 */
    s32 step;           /* 0x004 */
    s32 frame_count;    /* 0x008 */
    s32 result;         /* 0x00C */
    s16 page_index;     /* 0x010 */
    u8 pad_012[0x06];   /* 0x012 */
    s16 mc_slot_choice; /* 0x018 */
    u8 pad_01A[0x76];   /* 0x01A */
    s16 sub_state;      /* 0x090 */
} ItemSaveShopMenuWork;

extern ItemSaveShopCdArchive cd_archive_state;
extern s16 item_save_icon_cd_offset;
extern s32 entity_altar_craft_mode;
extern ItemSaveShopGemSlot entity_altar_gem_slots[];
extern s32 ring_menu_open_mode;
extern s32 item_shop_gems_owned;
extern s32 item_shop_active_index;
extern s32 item_menu_icon_enabled;
extern s32 item_cursor_pos_x;
extern s32 item_cursor_pos_y;
extern s32 item_cursor_target_x;
extern s32 item_cursor_target_y;
extern s32 item_mc_selected_port;
extern s32 item_altar_ui_flag;
extern ItemSaveShopGemSlot *item_altar_gem_slot_ptrs[];

extern ItemSaveShopTexState *item_tex_state;
extern ItemSaveShopMenuWork ring_menu_work;
extern ItemSaveShopMenuBuffer *ring_menu_buffer;
extern ItemSaveShopListEntry *ring_menu_list_entries;
extern s32 ring_menu_entry_count;
extern s8 magic_level_table[];
extern u8 *stage_asset_buf_c;

extern void item_draw_menu_screen_frame(void);
extern void item_draw_menu_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern void item_draw_gem_slot_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern void item_draw_status_summary_panel(s32 pos_x, s32 pos_y);
extern void sound_draw_clock_header(s32 pos_x, s32 pos_y);
extern void sound_draw_element_stats(s32 pos_x, s32 pos_y, s32 width, s32 show_preview);
extern void effect_draw_menu_cursor(s32 pos_x, s32 pos_y, s32 mode);
extern void effect_open_config_menu(s32 menu_id, s32 selected);
extern s32 effect_update_config_menu(s32 menu_id, s32 mode);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
extern void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
extern void item_act_c_reset_list_menu(ItemSaveShopListMenu *menu);
extern void item_act_c_clear_ring_slots(void);
extern void item_act_g_reset_cd_req(void);
extern void item_w44_h_clear_icon_flag(void);
extern void item_w44_h_set_icon_flag(void);
extern void ring_build_shop_list(s32 shop_idx);
extern void ring_clear_menu_selection(void);
extern void libdev_recalc_player_elem_stats(void);
extern s32 save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);
extern s32 ui_mc_save_step_dispatch(void);
extern void McSave_InitWork(s32 port, s32 mode);

void item_step_load_data_menu(void);
void item_step_load_card_exec(void);
void item_step_save_data_menu(void);
void item_step_save_card_exec(void);
u8 *item_init_gem_shop_menu(s32 shop_idx, u8 *menu_buf);

#endif
