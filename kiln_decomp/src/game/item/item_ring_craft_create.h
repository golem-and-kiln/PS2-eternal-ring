/* Ring crafting altar creation flow and crafted ring swap completion helpers. */
#ifndef ER_ITEM_ITEM_RING_CRAFT_CREATE_H
#define ER_ITEM_ITEM_RING_CRAFT_CREATE_H

#include "common.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} ItemRingCreateSplitWord;

typedef struct {
    u8 category; /* 0x00 */
    s8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} ItemRingCreateListEntry;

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
} ItemRingCreateListMenu;

typedef struct {
    u8 pad_0000[0x0220];              /* 0x0000 */
    ItemRingCreateListMenu list_menu; /* 0x0220 */
    char names[64][20];               /* 0x0240 */
    u8 pad_0740[0x0F00];              /* 0x0740 */
    u8 icon_ids[64];                  /* 0x1640 */
    u8 pad_1680[0x00C0];              /* 0x1680 */
    u8 magic_ids[64];                 /* 0x1740 */
    u8 pad_1780[0x01C0];              /* 0x1780 */
    u8 categories[64];                /* 0x1940 */
} ItemRingCreateMenuBuffer;

typedef struct {
    u8 pad_00[0x30]; /* 0x00 */
    s32 slot_timer;  /* 0x30 */
    u8 magic_id;     /* 0x34 */
    u8 pad_35[0x4B]; /* 0x35 */
} ItemRingCreateGemSlot;

typedef struct {
    s32 state;           /* 0x00 */
    s16 step;            /* 0x04 */
    s16 slot_state;      /* 0x06 */
    u8 pad_08[0x08];     /* 0x08 */
    s16 sub_state;       /* 0x10 */
    s16 sub_step;        /* 0x12 */
    u8 pad_14[0x0C];     /* 0x14 */
    s32 base_ring_id;    /* 0x20 */
    u8 *icon_tex_buf;    /* 0x24 */
    u8 pad_28[0x04];     /* 0x28 */
    s32 crafted_ring_id; /* 0x2C */
    s32 upload_active;   /* 0x30 */
    s32 fade_alpha;      /* 0x34 */
} ItemRingCreateTexState;

typedef struct {
    s8 item_count;      /* 0x000 */
    s8 open_frames;     /* 0x001 */
    s16 width;          /* 0x002 */
    s16 start_x;        /* 0x004 */
    s16 start_y;        /* 0x006 */
    s16 target_x;       /* 0x008 */
    s16 target_y;       /* 0x00A */
    s32 flags;          /* 0x00C */
    s8 labels[8][0x50]; /* 0x010 */
    u8 pad_290[0x38];   /* 0x290 */
} ItemRingCreateConfigMenu;

typedef struct {
    u8 pad_00[0x60];             /* 0x000 */
    u32 ring_discovered_mask[4]; /* 0x060 */
    u8 pad_70[0x1F2];            /* 0x070 */
    u8 equipped_rings[10];       /* 0x262 */
} ItemRingCreateGameWork;

extern s8 item_magic_level_labels[][8];
extern s32 item_ring_craft_frame_count;
extern ItemRingCreateGemSlot *item_altar_gem_slot_ptrs[];
extern ItemRingCreateConfigMenu effect_config_menus[];
extern ItemRingCreateTexState *item_tex_state;
extern ItemRingCreateMenuBuffer *ring_menu_buffer;
extern ItemRingCreateListEntry *ring_menu_list_entries;
extern s32 ring_menu_entry_count;
extern u8 *spell_entry_table;
extern u8 *magic_info_table;
extern u8 magic_level_table[];
extern u8 ring_owned_counts[];
extern ItemRingCreateGameWork game_work_state;
extern ItemRingCreateSplitWord pad_buttons_held;
extern s32 pad_buttons_pressed;

extern void ring_build_filtered_list(s32 category_filter, s32 equip_filter);
extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_menu_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern void item_draw_gem_slot_bar(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
extern s16 item_step_list_menu(ItemRingCreateListMenu *menu);
extern s32 item_poll_menu_repeat_input(s32 repeat_interval);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, s8 *text);
extern s32 libdev_craft_ring(ItemRingCreateGemSlot **gem_slots);
extern s32 libdev_spawn_script_vm(s32 script_id, s32 target);
extern void libdev_recalc_player_elem_stats(void);

extern void effect_emit_a_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 shade, s32 alpha);
extern void item_act_c_clear_ring_slots(void);
extern void item_act_c_reset_list_menu(ItemRingCreateListMenu *menu);
extern void item_act_d_draw_page_tabs(s32 page, s32 show_all);
extern void item_act_d_reset_menu_slots(void);
extern void item_act_g_play_cancel_sfx(s32 sfx_id);
extern void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void item_act_h_draw_text_fmt_c(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void ring_build_magic_list(void);
extern void ring_upload_64x64_texture(s32 tex_vram, void *tex_data);

void item_ring_craft_step_create(void);
void item_ring_craft_step_swap(void);

#endif
