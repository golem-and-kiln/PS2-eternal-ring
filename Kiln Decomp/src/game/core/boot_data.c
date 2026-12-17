/* Boot-time subsystem initialization and common archive table binding. */
#include "core/boot_data.h"
#include "core/game.h"
#include "core/memory.h"

extern u8 *enemy_particle_load_model_pack(u8 *pool_ptr);
// match: s32 return preserves caller register allocation in Boot_InitSubsystems
extern s32 item_w29_c_load_se_voice_bank(void);
extern void Sound_InitAudioSystem(void);
extern u8 *ring_init_tex_table(u8 *data);
extern void item_act_h_reset_font_state(void);
// match: s32 return preserves caller register allocation ($v1) in Boot_LoadCommonArchive
extern s32 item_act_h_init_font_data(u8 *data);
extern s32 save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);

void Boot_InitSubsystems(void) {
    Memory_InitArenas();
    item_act_h_reset_font_state();
    memory_sub_pool_ptr = enemy_particle_load_model_pack(memory_sub_pool_ptr);
    Sound_InitAudioSystem();
    item_w29_c_load_se_voice_bank();
    common_archive_ptr = common_archive_buf;
    Boot_LoadCommonArchive(common_archive_ptr);
    game_work_state.boot_flags[0] = 0;
    game_work_state.boot_flags[1] = 0;
    game_work_state.boot_flags[2] = 0;
    game_work_state.boot_flags[3] = 2;
}

void Boot_LoadCommonArchive(u8 *archive_buf) {
    CommonArchiveEntry *entries[32];
    CommonArchiveHeader *header;
    CommonArchiveEntry *entry_cursor;
    s32 entry_index;

    save_cd_read_entry(4, (char *)archive_buf, 0, 1);
    header = (CommonArchiveHeader *)archive_buf;
    entry_cursor = (CommonArchiveEntry *)(header + 1);
    for (entry_index = 0; entry_index < header->entry_count; entry_index++) {
        entries[entry_index] = entry_cursor;
        entry_cursor++;
    }
    item_act_h_init_font_data(archive_buf + entries[0]->offset);
    ring_init_tex_table(archive_buf + entries[1]->offset);
    enemy_def_table = archive_buf + entries[2]->offset;
    spell_def_table = archive_buf + entries[3]->offset;
    spell_entry_table = archive_buf + entries[4]->offset;
    ring_info_table = archive_buf + entries[5]->offset;
    item_info_table = archive_buf + entries[6]->offset;
    magic_info_table = archive_buf + entries[7]->offset;
}
