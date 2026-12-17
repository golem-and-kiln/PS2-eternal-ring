/* Ring, item, and magic menu management and icon texture upload helpers. */
#ifndef ER_RING_RING_OPS_H
#define ER_RING_RING_OPS_H

#include "common.h"
#include "core/game.h"

typedef struct {
    s8 active;     /* 0x00 */
    s8 kind;       /* 0x01 */
    u8 pad_02;     /* 0x02 */
    s8 mode;       /* 0x03 */
    s32 param;     /* 0x04 */
    f32 scale;     /* 0x08 */
    s16 item_id;   /* 0x0C */
    u8 pad_0E[2];  /* 0x0E */
    f32 pos_x;     /* 0x10 */
    f32 pos_y;     /* 0x14 */
    f32 pos_z;     /* 0x18 */
    u8 pad_1C[16]; /* 0x1C */
    s32 msg_id;    /* 0x2C */
    u8 pad_30[8];  /* 0x30 */
    s16 duration;  /* 0x38 */
    u8 pad_3A[70]; /* 0x3A */
} RingPromptSlot;

typedef struct {
    u8 category;  /* 0x00 */
    u8 slot_id;   /* 0x01 */
    u8 quantity;  /* 0x02 */
    u8 pad_03;    /* 0x03 */
} RingMenuListEntry;

typedef struct {
    u8 pad_00[0x20];                   /* 0x0000 */
    RingMenuListEntry list_items[128]; /* 0x0020 */
    u8 pad_0220[0x12];                 /* 0x0220 */
    s16 menu_mode;                     /* 0x0232 */
    u8 pad_0234[0x0C];                 /* 0x0234 */
    s8 names[64][20];                  /* 0x0240 */
    u8 pad_0740[0xF00];                /* 0x0740 */
    u8 icon_ids[64];                   /* 0x1640 */
    u8 pad_1680[0xC0];                 /* 0x1680 */
    u8 magic_ids[64];                  /* 0x1740 */
    u8 pad_1780[0xC0];                 /* 0x1780 */
    u8 flags[64];                      /* 0x1840 */
    u8 slot_indices[64];               /* 0x1880 */
    u8 item_kinds[64];                 /* 0x18C0 */
    u8 entry_types[64];                /* 0x1900 */
    u8 categories[64];                 /* 0x1940 */
    u8 pad_1980[0x880];                /* 0x1980 */
    u8 desc_buf[0x8000];               /* 0x2200 */
} RingMenuBuffer;

typedef struct {
    s32 state;           /* 0x000 */
    s32 step;            /* 0x004 */
    s32 frame_count;     /* 0x008 */
    s32 result;          /* 0x00C */
    s16 page_index;      /* 0x010 */
    u8 pad_012[0x7E];    /* 0x012 */
    s16 equip_slots[64]; /* 0x090 */
    s16 pending_slot;    /* 0x110 */
    u8 pad_112[0x42];    /* 0x112 */
} RingMenuWork;

typedef struct {
    s8 active;     /* 0x00 */
    s8 kind;       /* 0x01 */
    s16 item_id;   /* 0x02 */
    u8 count;      /* 0x04 */
    u8 pad_05[11]; /* 0x05 */
} RingShopSlot;

extern RingPromptSlot se_voice_slots[64];
extern RingMenuWork ring_menu_work;
extern s16 ring_menu_equip_slots[];
extern RingMenuBuffer *ring_menu_buffer;
extern RingMenuListEntry *ring_menu_list_entries;
extern s32 ring_menu_entry_count;
extern u32 ring_icon_flags[];
extern u32 item_icon_flags[];
extern u32 ring_owned_counts[];
extern u32 magic_level_table[];
extern s8 ring_accessory_name_buf[];
extern RingShopSlot shop_inventory_slots[][64];
extern u8 item_category_table[];
extern const s8 ring_item_code_fmt[];
extern const s8 ring_empty_name_fmt[];
extern const s8 ring_entry_name_fmt[];
extern u8 *stage_asset_buf_a;
extern u8 *item_info_table;
extern u8 *magic_info_table;
extern u8 *ring_info_table;

extern s32 item_get_ring_category(s32 ring_id);
extern void item_act_a_draw_item_icon(s32 kind, s32 button, s32 pos_x, s32 pos_y);
extern void item_act_g_request_cd_read(s32 id, void *dst);
extern void item_draw_font_text_blend(s32 param0, s32 param1, s8 *name);

void ring_update_prompt_param(s32 slot_idx, s32 item_id, f32 scale);
void ring_format_item_code(s32 param0, s32 param1, s8 *suffix, s32 code_num);
void ring_draw_menu_prompts(void);
void ring_build_owned_list(void);
void ring_build_magic_list(void);
void ring_build_shop_list(s32 shop_idx);
void ring_build_magic_menu_entries(void);
void ring_format_accessory_name(void);
void ring_clear_menu_selection(void);
void ring_upload_64x64_texture(s32 tex_vram, void *tex_data);
void ring_upload_256x64_texture(s32 tex_vram, void *tex_data);
void ring_load_category_desc(s32 category, s32 item_id);
void ring_load_ring_desc(s32 ring_id, void *dst);
void ring_load_magic_desc(s32 magic_id);

#endif
