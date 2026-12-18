/* Ring crafting altar menu initialization, root navigation, and magic preview rendering. */
#ifndef ER_ITEM_ITEM_RING_CRAFT_MENU_H
#define ER_ITEM_ITEM_RING_CRAFT_MENU_H

#include "common.h"

typedef struct {
    u8 category; /* 0x00 */
    u8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} ItemRingCraftListEntry;

typedef struct {
    u8 pad_00[0x20];                       /* 0x0000 */
    ItemRingCraftListEntry list_items[128]; /* 0x0020 */
    u8 pad_0220[0x9FE0];                   /* 0x0220 */
} ItemRingCraftMenuBuffer;                 /* 0xA200 */

typedef struct {
    u8 pad_00[0x30]; /* 0x00 */
    s32 slot_timer;  /* 0x30 */
    u8 active;       /* 0x34 */
    u8 pad_35[0x4B]; /* 0x35 */
} ItemRingCraftGemSlot;

typedef struct {
    s32 state;           /* 0x00 */
    s16 step;            /* 0x04 */
    s16 slot_state;      /* 0x06 */
    s32 frame_count;     /* 0x08 */
    u8 *magic_tex_buf;   /* 0x0C */
    s16 sub_state;       /* 0x10 */
    s16 close_flag;      /* 0x12 */
    s16 selected_mode;   /* 0x14 */
    s16 sub_anim_step;   /* 0x16 */
    u8 pad_18[0x0C];     /* 0x18 */
    u8 *icon_tex_buf;    /* 0x24 */
    u8 pad_28[0x08];     /* 0x28 */
    s32 upload_active;   /* 0x30 */
    s32 fade_alpha;      /* 0x34 */
} ItemRingCraftMenuState;

typedef struct {
    s32 state;       /* 0x00 */
    s32 step;        /* 0x04 */
    s32 frame_count; /* 0x08 */
    s32 result;      /* 0x0C */
    s16 page_index;  /* 0x10 */
    s16 pad_12;      /* 0x12 */
} ItemRingCraftMenuWork;

typedef struct {
    s8 item_count;       /* 0x000 */
    s8 open_frames;      /* 0x001 */
    s16 width;           /* 0x002 */
    s16 start_x;         /* 0x004 */
    s16 start_y;         /* 0x006 */
    s16 target_x;        /* 0x008 */
    s16 target_y;        /* 0x00A */
    s32 flags;           /* 0x00C */
    s8 labels[8][0x50];  /* 0x010 */
    u8 pad_290[0x38];    /* 0x290 */
} ItemRingCraftConfigMenu;

extern s32 entity_altar_craft_mode;
extern ItemRingCraftGemSlot entity_altar_gem_slots[];
extern s32 item_ring_menu_action_flag;
extern s32 item_shop_gems_owned;
extern s32 item_menu_icon_enabled;
extern s32 item_cursor_pos_x;
extern s32 item_cursor_pos_y;
extern s32 item_cursor_target_x;
extern s32 item_cursor_target_y;
extern s32 item_altar_ui_flag;
extern u32 item_ring_owned_mask[];
extern ItemRingCraftGemSlot *item_altar_gem_slot_ptrs[];

extern ItemRingCraftMenuState *item_tex_state;
extern ItemRingCraftMenuWork ring_menu_work;
extern ItemRingCraftMenuBuffer *ring_menu_buffer;
extern ItemRingCraftListEntry *ring_menu_list_entries;
extern ItemRingCraftConfigMenu effect_config_menus[];
extern s8 magic_level_table[];
extern s8 ring_owned_counts[];
extern u8 *stage_asset_buf_a;

extern void gfx_set_gs_alpha(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void ring_upload_stage_tex_page(s32 magic_id, s32 half_index);
extern void ring_draw_shaded_quad(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_menu_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern void effect_open_config_menu(s32 menu_id, s32 selected);
extern s32 effect_update_config_menu(s32 menu_id, s32 mode);
extern void item_ring_craft_step_create(void);
extern void item_ring_craft_step_swap(void);
extern void item_ring_craft_step_extract(void);
extern void item_ring_craft_step_confirm(void);
extern void item_step_ring_catalog_menu(void);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, s8 *text);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern void libdev_recalc_player_elem_stats(s16 *level_ptr);

extern void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
extern void item_act_c_clear_ring_slots(void);
extern void item_act_d_reset_menu_slots(void);
extern s32 item_act_g_poll_cd_read(void);
extern void item_act_g_reset_cd_req(void);

void item_draw_magic_preview(s32 magic_id);
u8 *item_ring_craft_menu_init(u8 *icon_tex_buf, u8 *menu_buf);
s32 item_ring_craft_menu_update(void);
void item_ring_craft_menu_root(void);

#endif
