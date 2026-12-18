/* Stage reset and spell aura re-initialization helpers (0x00125330 - 0x001254F7). */
#include <stdint.h>
#include "common.h"
#include "core/core_w32_d.h"

void core_w32_d_reset_stage_and_spells(void) {
    s32 saved_timer;

    Memory_ZeroWords(entity_altar_fx_ctrl, 0x20);
    Memory_ZeroWords(entity_stage_event_fx_xform, 0x20);
    entity_w49_c_init_controllers(stage_control->active_slots, active_actor_slots, stage_actor_model_slots);
    libdev_update_all_actor_ranges();
    core_recalc_equipped_ring_flags();
    stage_init_table[current_stage_id]();
    libdev_spawn_script_vm(0x7FFF, 0);
    entity_init_stage_prop_drops(current_stage_id);
    core_sync_player_stage_ground();
    core_snap_actors_to_stage_floor();

    if (player_render_work.aura_timer_a != 0) {
        saved_timer = player_render_work.aura_timer_a;
        effect_w29_b_spawn_spell(
            ((CoreW32DSpellDef *)(spell_def_table + (((CoreW32DSpellEntry *)spell_entry_table)[0x55].spell_table_idx << 6)))->spell_id,
            game_camera.pos,
            game_camera.rot,
            (s32)(uintptr_t)((CoreW32DSpellEntry *)spell_entry_table)[0x55].payload,
            0x100
        );
        player_render_work.aura_timer_a = saved_timer;
    }
    if (player_render_work.aura_timer_b != 0) {
        saved_timer = player_render_work.aura_timer_b;
        effect_w29_b_spawn_spell(
            ((CoreW32DSpellDef *)(spell_def_table + (((CoreW32DSpellEntry *)spell_entry_table)[0x2F].spell_table_idx << 6)))->spell_id,
            game_camera.pos,
            game_camera.rot,
            (s32)(uintptr_t)((CoreW32DSpellEntry *)spell_entry_table)[0x2F].payload,
            0x100
        );
        player_render_work.aura_timer_b = saved_timer;
    }
    if (player_render_work.aura_timer_c != 0) {
        saved_timer = player_render_work.aura_timer_c;
        effect_w29_b_spawn_spell(
            ((CoreW32DSpellDef *)(spell_def_table + (((CoreW32DSpellEntry *)spell_entry_table)[0x42].spell_table_idx << 6)))->spell_id,
            game_camera.pos,
            game_camera.rot,
            (s32)(uintptr_t)((CoreW32DSpellEntry *)spell_entry_table)[0x42].payload,
            0x100
        );
        player_render_work.aura_timer_c = saved_timer;
    }
    if (player_render_work.aura_timer_d != 0) {
        saved_timer = player_render_work.aura_timer_d;
        effect_w29_b_spawn_spell(
            ((CoreW32DSpellDef *)(spell_def_table + (((CoreW32DSpellEntry *)spell_entry_table)[0x44].spell_table_idx << 6)))->spell_id,
            game_camera.pos,
            game_camera.rot,
            (s32)(uintptr_t)((CoreW32DSpellEntry *)spell_entry_table)[0x44].payload,
            0x100
        );
        player_render_work.aura_timer_d = saved_timer;
    }
}

void core_w32_d_noop_a(void) {
}

void core_w32_d_noop_b(void) {
}
