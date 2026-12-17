/* Item menu prompt polling, label text formatting, footer icons, and particle updates. */
#ifndef ER_ITEM_ITEM_W44_H_H
#define ER_ITEM_ITEM_W44_H_H

#include "common.h"

typedef struct ItemW44HParticle {
    u8 pad_00[0x20]; /* 0x00 */
    s32 active_id;   /* 0x20 */
    s32 type;        /* 0x24 */
    s32 timer;       /* 0x28 */
    u8 pad_2C[0x64]; /* 0x2C */
} ItemW44HParticle;  /* 0x90 */

typedef void (*ItemW44HParticleUpdateFn)(ItemW44HParticle *particle);

extern s8 ui_mc_save_slot_label_bufs[][0x50];
extern ItemW44HParticleUpdateFn item_particle_update_funcs[];
extern ItemW44HParticle *item_particle_pool;
extern const s8 ring_entry_name_fmt[];
extern s32 item_menu_icon_enabled;

extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth);
extern s32 effect_update_config_menu(s32 mode, s32 param1);
extern void item_act_a_draw_item_icon(s32 mode, s32 icon_idx, s32 pos_x, s32 pos_y);

s32 item_w44_h_poll_menu_choice(s32 mode);
void item_w44_h_set_label_text(s32 slot_idx, const s8 *text);
void item_w44_h_format_label_text(s32 slot_idx, const s8 *text);
void item_w44_h_draw_panel_default(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth);
void item_w44_h_clear_icon_flag(void);
void item_w44_h_set_icon_flag(void);
void item_w44_h_draw_footer_icons(s32 mode);
void item_w44_h_update_particles(void);

#endif
