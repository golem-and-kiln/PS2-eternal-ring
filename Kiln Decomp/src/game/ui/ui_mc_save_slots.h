/* Memory card slot scanning, header formatting, and save/load confirmation UI. */
#ifndef ER_UI_UI_MC_SAVE_SLOTS_H
#define ER_UI_UI_MC_SAVE_SLOTS_H

#include "common.h"
#include "input/pad.h"
#include "ui/ui_overlay_and_mc_save.h"

extern char mc_save_area_names[][0x20];

extern void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void effect_draw_solid_rect(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 color, s32 alpha);

s32 ui_mc_save_poll_card_info(void);

#endif
