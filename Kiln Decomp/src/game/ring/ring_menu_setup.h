/* Ring menu texture table setup, state stepping, list building, and quad drawing. */
#ifndef ER_RING_RING_MENU_SETUP_H
#define ER_RING_RING_MENU_SETUP_H

#include "common.h"

typedef struct {
    s16 width;        /* 0x00 */
    s16 height;       /* 0x02 */
    s32 pixel_offset; /* 0x04 */
    s32 clut_offset;  /* 0x08 */
    s32 reserved;     /* 0x0C */
} RingMenuTexEntry;

typedef struct {
    u8 category; /* 0x00 */
    u8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} RingMenuListSlot;

typedef struct {
    u8 pad_00[0x20];                  /* 0x0000 */
    RingMenuListSlot list_items[128]; /* 0x0020 */
    u8 pad_0220[0x9FE0];              /* 0x0220 */
} RingMenuWorkBuffer;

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
} RingMenuCtrlState;

typedef struct {
    u8 pad_00[0x20];           /* 0x000 */
    u16 elem_levels[8];        /* 0x020 */
    u8 pad_30[0x60];           /* 0x030 */
    u16 menu_elem_levels[8];   /* 0x090 */
    u8 pad_A0[0x1C7];          /* 0x0A0 */
    u8 equipped_attr_rings[5]; /* 0x267 */
    u8 pad_26C[0x294];         /* 0x26C */
} RingMenuGameState;

typedef struct {
    u8 pad_00[0x06]; /* 0x00 */
    s8 category;     /* 0x06 */
    u8 pad_07[0x39]; /* 0x07 */
    s8 name[0xC0];   /* 0x40 */
} RingMenuSpellEntry;

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} RingMenuPadWord;

typedef void (*RingMenuStateHandler)(s32 param);

extern u8 equipped_spell_slots[];
extern s8 ring_magic_ring_names[][0x50];
extern s8 ring_attr_ring_names[][0x50];
extern RingMenuStateHandler ring_menu_state_handlers[];
extern const s8 ring_empty_name_fmt[];
extern const s8 ring_entry_name_fmt[];
extern s32 ring_menu_open_mode;
extern s32 item_shop_gems_owned;
extern s32 item_menu_icon_enabled;
extern u8 *ring_tex_data_base;
extern s32 item_cursor_pos_x;
extern s32 item_cursor_pos_y;
extern s32 item_cursor_target_x;
extern s32 item_cursor_target_y;
extern RingMenuTexEntry *ring_tex_entries[128];
extern s32 item_altar_ui_flag;

extern RingMenuCtrlState ring_menu_work;
extern RingMenuWorkBuffer *ring_menu_buffer;
extern RingMenuListSlot *ring_menu_list_entries;
extern s32 ring_menu_entry_count;
extern u32 magic_level_table[];
extern u32 ring_owned_counts[];
extern u8 *spell_entry_table;
extern RingMenuGameState game_work_state;
extern RingMenuPadWord pad_buttons_held;
extern s32 pad_buttons_pressed;
extern u8 *stage_asset_buf_a;

extern void libdev_recalc_player_elem_stats(void);
extern void item_act_g_reset_cd_req(void);
extern void item_act_g_play_cancel_sfx(s32 sfx_id);
extern void item_update_and_draw_cursor(void);
extern void ring_draw_menu_prompts(void);
extern void item_act_g_noop_b(void);
extern void Sound_StepAndPollBgm(void);
extern s32 item_get_ring_category(s32 ring_id);
extern void Texture_SendTexFlush(void);
extern void gfx_set_gs_alpha(s32 mode_a, s32 mode_b, s32 mode_c, s32 mode_d, s32 mode_e, s32 mode_f);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);

u8 *ring_init_tex_table(u8 *tex_archive);
void ring_open_menu(s32 mode, void *menu_buf);
s32 ring_step_menu(void);
void ring_build_filtered_list(s32 target_category, s32 exclude_equipped);
void ring_update_equipped_names(void);
void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
void ring_upload_stage_tex_page(s32 unused_param, s32 page_idx);
void ring_draw_shaded_quad(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 shade);

#endif
