/* Stage model, texture table, and spell slot archive initialization (0x00100E00 - 0x00100EC0). */
#include "common.h"
#include "core/core_w44_b.h"

void core_w44_b_init_stage_resources(void) {
    s32 slot_idx;
    CoreW44BSpellEntry *entry;

    if (player_render_work.stage_id != 0) {
        item_w29_c_load_stage_data(memory_stage_pool_base, player_render_work.stage_id);
        item_w29_c_init_stage_model(stage_model_work, memory_stage_pool_base, player_render_work.stage_id);
    }
    Texture_UploadTable(tex_table_base_ptr, 1);
    for (slot_idx = 0; slot_idx < 5; slot_idx++) {
        entry = (CoreW44BSpellEntry *)(spell_entry_table + (equipped_spell_slots[slot_idx] << 8));
        if (entry->load_flag > 0) {
            save_cd_read_entry(entry->entry_id + 0x5DC, stage_asset_buf_a, 1, 1);
            gfx_cache_texture_table_slot(stage_asset_buf_a, slot_idx);
        }
    }
}
