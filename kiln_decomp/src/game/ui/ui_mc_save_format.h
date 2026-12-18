/* Memory card format confirmation, card formatting progress, and card-switched prompt UI. */
#ifndef ER_UI_UI_MC_SAVE_FORMAT_H
#define ER_UI_UI_MC_SAVE_FORMAT_H

#include "common.h"
#include "input/pad.h"
#include "ui/ui_mc_save_slots.h"

s32 mc_save_step_confirm_format(void);
s32 mc_save_step_format_card(void);
s32 mc_save_step_confirm_cancel(void);

#endif
