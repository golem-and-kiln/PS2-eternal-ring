/* Item menu slot reset, tab prompt drawing, and close animation helpers. */
#ifndef ER_ITEM_ITEM_ACT_D_H
#define ER_ITEM_ITEM_ACT_D_H

#include "common.h"

typedef struct {
    u8 pad_00[0x30];
    s32 step_state;
    u8 active;
    u8 pad_35[0x4B];
} ItemActDSlot;

typedef struct {
    s32 state;
    s16 sub_state;
    s16 pad_06;
    s32 pad_08;
    void *pad_0C;
    s16 pad_10;
    s16 pad_12;
    s16 pad_14;
    s16 pad_16;
    u8 pad_18[0x08];
    s32 timer;
    s32 mode;
    u8 pad_28[0x04];
    s32 pad_2C;
    s32 pad_30;
    s32 pad_34;
    u8 pad_38[0x7C8];
} ItemActDMenuState;

typedef struct {
    s32 state;
    s32 step;
    s32 frame_count;
    s32 result;
    s16 page_index;
    s16 pad_12;
    s16 pad_14;
    s16 pad_16;
    u8 pad_18[0x78];
    s16 equip_slots[64];
} ItemActDRingMenuWork;

extern s8 str_choose_a_ring[];
extern s8 str_item_tab_cancel[];
extern s8 str_choose_location_prompt[];
extern s8 str_ring_craft_reset_label[];
extern s8 str_combine_dimmed_label[];
extern s8 str_ring_combine_enabled[];
extern s8 str_choose_gem_to_combine[];
extern s8 str_ring_combine_ok[];
extern ItemActDMenuState *item_tex_state;
extern ItemActDRingMenuWork ring_menu_work;
extern ItemActDSlot *item_altar_gem_slot_ptrs[];

extern void item_draw_menu_screen_frame(void);
extern void item_draw_status_summary_panel(s32 x, s32 y);
extern void sound_draw_clock_header(s32 x, s32 y);
extern void sound_draw_element_stats(s32 x, s32 y, s32 height, s32 active);
extern s32 effect_update_config_menu(s32 mode, s32 param1);
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);

extern void effect_emit_a_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 shade, s32 alpha);
extern void ring_clear_menu_selection(void);

void item_act_d_reset_menu_slots(void);
void item_act_d_draw_page_tabs(s32 page, s32 show_all);
void item_act_d_close_ring_menu(void);

#endif
