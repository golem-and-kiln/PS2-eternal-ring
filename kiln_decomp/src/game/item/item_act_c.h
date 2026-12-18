/* Item list reset and ring slot texture/state helpers. */
#ifndef ER_ITEM_ITEM_ACT_C_H
#define ER_ITEM_ITEM_ACT_C_H

#include "common.h"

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
} ItemActCListMenu;

typedef struct {
    u8 pad_00[0x06];   /* 0x00 */
    s16 slot_state;    /* 0x06 */
    u8 pad_08[0x04];   /* 0x08 */
    u8 *magic_tex_buf; /* 0x0C */
    s16 slots[8];      /* 0x10 */
    u8 pad_20[0x04];   /* 0x20 */
    u8 *icon_tex_buf;  /* 0x24 */
    u8 pad_28[0x04];   /* 0x28 */
    s32 slot_idx;      /* 0x2C */
    s32 upload_active; /* 0x30 */
} ItemActCTexState;

extern ItemActCTexState *item_tex_state;

extern void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
extern void ring_upload_64x64_texture(s32 tex_vram, void *tex_data);

void item_act_c_reset_list_menu(ItemActCListMenu *menu);
void item_act_c_upload_slot_icon(void);
void item_act_c_clear_ring_slots(void);

#endif
