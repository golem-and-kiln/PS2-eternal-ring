/* Save data buffer unpacking into game state arrays. */
#include "common.h"
#include "core/game.h"
#include "core/memory.h"
#include "save/save_ops.h"

s32 SaveData_UnpackBuffer(void) {
    SavePackBuffer *pack_buf = (SavePackBuffer *)stage_asset_buf_a;

    if (pack_buf->valid != 1) {
        return 1;
    }
    Memory_CopyWords(game_clock_state, pack_buf->clock_state, 6);
    Memory_CopyWords(&player_render_work, pack_buf->render_work, 0x80);
    Memory_CopyWords(&game_work_state, pack_buf->game_work, 0x140);
    Memory_CopyWords(stage_world_flags, pack_buf->field_state_a, 0x640);
    Memory_CopyWords(stage_field_state_b, pack_buf->field_state_b, 0x190);
    Memory_CopyWords(stage_entity_spawn_flags, pack_buf->field_state_c, 0x320);
    Memory_CopyWords(&save_camera_anchor, pack_buf->camera_anchor, 0x10);
    Memory_CopyWords(stage_prop_placements, pack_buf->map_state_a, 0x1400);
    Memory_CopyWords(stage_actor_placements, pack_buf->map_state_b, 0x1400);
    Memory_CopyWords(ring_icon_flags, pack_buf->item_flags_a, 4);
    Memory_CopyWords(item_icon_flags, pack_buf->item_flags_b, 0x20);
    Memory_CopyWords(ring_owned_counts, pack_buf->ring_counts, 0x20);
    Memory_CopyWords(magic_level_table, pack_buf->magic_levels, 0x10);
    game_work_state.pad26D[0x17] = 0;
    game_work_state.pad_mode_locked = 0;
    game_work_state.clock_pause_b = 0;
    return 0;
}
