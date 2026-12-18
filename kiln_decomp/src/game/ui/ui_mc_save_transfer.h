/* Memory card directory creation, save/load transfer steps, and format confirmation prompt. */
#ifndef ER_UI_UI_MC_SAVE_TRANSFER_H
#define ER_UI_UI_MC_SAVE_TRANSFER_H

#include "common.h"
#include "input/pad.h"
#include "ui/ui_mc_save_slots.h"

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void save_pack_game_state_buffer(void);
extern void save_build_mc_icon_sys(void);

s32 ui_mc_save_create_slot_dir(void);
s32 mc_save_step_save_slot(void);
s32 mc_save_step_load_slot(void);
s32 mc_save_step_confirm_overwrite(void);

#endif
