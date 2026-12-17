/* Gem shop menu state machine, prompt box UI, button repeat polling, and 3D SE spatial math. */
#ifndef ER_ITEM_ITEM_SHOP_UI_H
#define ER_ITEM_ITEM_SHOP_UI_H

#include "common.h"
#include "input/pad.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} ItemShopSplitWord;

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
} ItemShopListMenu;

typedef struct {
    u8 pad_0000[0x220];          /* 0x0000 */
    ItemShopListMenu list_menu;  /* 0x0220 */
    u8 pad_0240[0x1600];         /* 0x0240 */
    u8 flags[64];                /* 0x1840 */
    u8 slot_indices[64];         /* 0x1880 */
    u8 item_kinds[64];           /* 0x18C0 */
    u8 entry_types[64];          /* 0x1900 */
} ItemShopMenuBuffer;

typedef struct {
    s32 state;          /* 0x00 */
    u8 pad_04[2];       /* 0x04 */
    s16 confirm_choice; /* 0x06 */
} ItemShopTexState;

typedef struct {
    s32 state;       /* 0x00 */
    s32 step;        /* 0x04 */
    s32 frame_count; /* 0x08 */
    s32 result;      /* 0x0C */
} ItemShopMenuWork;

typedef struct {
    u8 pad_000[0x1A4];       /* 0x000 */
    s32 shop_purchase_count; /* 0x1A4 */
} ItemShopRenderWork;

typedef struct {
    s8 active;        /* 0x00 */
    s8 kind;          /* 0x01 */
    s16 item_id;      /* 0x02 */
    u8 count;         /* 0x04 */
    u8 pad_05;        /* 0x05 */
    s16 selected_qty; /* 0x06 */
    u8 pad_08[8];     /* 0x08 */
} ItemShopCartSlot;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} ItemShopCameraView;

typedef struct {
    s32 volume; /* 0x00 */
    s32 pan;    /* 0x04 */
    s32 bend;   /* 0x08 */
} ItemSeSpatialOutput;

extern ItemShopMenuWork ring_menu_work;
extern ItemShopMenuBuffer *ring_menu_buffer;
extern ItemShopTexState *item_tex_state;
extern ItemShopRenderWork player_render_work;
extern ItemShopCameraView game_camera;
extern ItemShopSplitWord pad_buttons_held;
extern ItemShopCartSlot shop_inventory_slots[][64];
extern ItemShopCartSlot item_shop_cart_slots[64];
extern s32 ring_menu_entry_count;
extern u8 *item_info_table;
extern u8 *ring_info_table;
extern u8 item_icon_flags[];
extern u8 ring_icon_flags[];
extern u8 magic_level_table[];
extern s32 item_shop_gems_owned;
extern s32 item_shop_gems_needed;
extern s32 item_shop_gems_selected;
extern s32 item_shop_active_index;
extern s32 item_pad_repeat_timer;
extern const char item_shop_fmt_gem_count[];
extern const char item_shop_label_yes[];
extern const char item_shop_label_yes_dim[];
extern const char item_shop_label_no[];
extern const char item_shop_label_no_dim[];

extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void ring_draw_shaded_quad(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_small_font_text(s32 pos_x, s32 pos_y, const char *text, s32 color_idx, s32 scale);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern void effect_draw_solid_rect(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 color, s32 alpha);
extern void item_calc_gem_cost_needed(void);
extern void item_calc_gem_selected_count(void);
extern s32 item_step_list_menu(ItemShopListMenu *menu);
extern void item_act_a_draw_item_icon(s32 mode, s32 icon_idx, s32 pos_x, s32 pos_y);
extern void item_act_c_reset_list_menu(ItemShopListMenu *menu);
extern void item_act_g_play_cancel_sfx(s32 sfx_id);
extern void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void item_act_h_draw_text_fmt_c(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void ring_build_magic_menu_entries(void);
extern void ring_build_shop_list(s32 shop_idx);
extern void ring_clear_menu_selection(void);
extern f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b);
extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);

s32 item_step_gem_shop_menu(void);
void ui_draw_prompt_box(s32 pos_x, s32 pos_y, s32 depth_z, s32 width, s32 height, s32 alpha);
s32 item_poll_menu_repeat_input(s32 repeat_interval);
s32 item_calc_se_spatial_params(f32 *listener_pos, f32 *source_pos, f32 max_range, s32 base_volume,
                                ItemSeSpatialOutput *out_spatial);

#endif
