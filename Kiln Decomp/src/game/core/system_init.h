/* System work-buffer clearing declarations. */
#ifndef ER_CORE_SYSTEM_INIT_H
#define ER_CORE_SYSTEM_INIT_H

#include "common.h"

void System_ClearWorkBuffers(void);

extern u32 game_camera[];
extern u32 stage_world_flags[];
extern u32 stage_field_state_b[];
extern u32 stage_entity_spawn_flags[];
extern u32 stage_prop_placements[];
extern u32 stage_actor_placements[];
extern u32 menu_state_work_buf[];
extern u32 entity_prop_drop_slots[];
extern u32 entity_prop_drop_models[];
extern u32 ring_icon_flags[];
extern u32 item_icon_flags[];
extern u32 ring_owned_counts[];
extern u32 magic_level_table[];
extern u32 memory_work_buf_primary[];
extern u32 effect_particle_params[];
extern u32 effect_particle_extra[];
extern u32 menu_spell_slots[];
extern s32 gfx_tex_vram_alt_bank;

#endif
