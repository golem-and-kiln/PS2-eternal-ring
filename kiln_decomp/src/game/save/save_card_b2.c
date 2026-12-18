/* Scripted bone/trig opcodes and CD archive initialization/read helpers. */
#include "common.h"
#include "save/save_card_b.h"

void save_card_b_get_entity_bone_pos(SaveCardBCmd *cmd) {
    f32 pos[4];
    s32 entity = script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);

    if (entity != 0) {
        gfx_find_nth_bone_marker_pos(entity, cmd->slots[2].value.as_s32, pos, cmd->slots[3].value.as_s32);
        save_w32_j_write_target_f32(&cmd->slots[3].target, pos[0]);
        save_w32_j_write_target_f32(&cmd->slots[4].target, pos[1]);
        save_w32_j_write_target_f32(&cmd->slots[5].target, pos[2]);
    }
    cmd->active = 0;
}

void save_card_b_eval_sin(SaveCardBCmd *cmd) {
    s32 idx = ((s32)((cmd->slots[0].value.as_f32 * 4096.0f) / TWO_PI) + 0x1000) % 0x1000;

    save_w32_j_write_target_f32(&cmd->slots[0].target, sin_cos_table[idx]);
    cmd->active = 0;
}

void save_card_b_eval_cos(SaveCardBCmd *cmd) {
    s32 idx = ((s32)((cmd->slots[0].value.as_f32 * 4096.0f) / TWO_PI) + 0x1000) % 0x1000;

    save_w32_j_write_target_f32(&cmd->slots[0].target, sin_cos_table[idx + 0x400]);
    cmd->active = 0;
}

void save_card_b_cd_init(void) {
    ((s32 (*)(s32))sceCdInit)(0);
}

s32 save_card_b_cd_search_file(const s8 *archive_path) {
    while (sceCdSearchFile((struct sceCdlFILE *)&cd_archive_state, (const char *)archive_path) == 0) {
    }
    FlushCache(0);
    return 1;
}

void save_card_b_cd_seek_entry(s32 entry_index) {
    ((s32 (*)(s32))sceCdSeek)(cd_archive_state.base_lsn + cd_archive_entries[entry_index].offset + 0x10);
}

void save_card_b_cd_seek_last(void) {
    ((s32 (*)(void))(void *)sceCdSeek)();
}

s32 save_card_b_cd_read_header(s32 start_sector, void *header_buf) {
    cd_archive_state.read_mode.spindlctrl = 1;
    cd_archive_state.read_mode.trycount = 0;
    cd_archive_state.read_mode.datapattern = 0;
    cd_archive_state.read_mode.pad = 0;
    FlushCache(0);
    while (sceCdRead(start_sector, 0x10, header_buf, cd_archive_read_mode) == 0) {
    }
    sceCdSync(0);
    FlushCache(0);
    return 0;
}
