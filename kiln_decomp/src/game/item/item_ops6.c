#include "item/item_ops.h"
#include <eekernel.h>
#include <libgraph.h>
#include <libsdr.h>

void Sound_ResetSpuAndReinit(void) {
    sceSdRemote(1, 0x8010, 0x800, 0xFCC);
    sceSdRemote(1, 0x8010, 0x801, 0xFCF);
    sceSdRemote(1, 0x8010, 0xF80, 0);
    sceSdRemote(1, 0x8010, 0x1080, 0);
    sceSdRemote(1, 0x8010, 0xF81, 0);
    sceSdRemote(1, 0x8010, 0x1081, 0);
    sceSdRemote(1, 0x8010, 0x980, 0x3FFF);
    sceSdRemote(1, 0x8010, 0xA80, 0x3FFF);
    sceSdRemote(1, 0x8010, 0x981, 0x3FFF);
    sceSdRemote(1, 0x8010, 0xA81, 0x3FFF);
    Sound_FreeExtraVoiceAndReset();
    SoundDriver_ReleaseAll();
    Sound_InitAudioSystem();
    item_w29_c_load_se_voice_bank();
    FlushCache(0);
    sceGsSyncV(0);
}

void Sound_PlayStreamedChunk(s32 table_row) {
    save_card_b_cd_seek_last(voice_adx_file_info[0] + voice_adx_sector_table[table_row][0]);
}

void Sound_StartStreamSlot(s32 table_row, s32 table_col) {
    if (sound_stream_active != 0) {
        SoundDriver_Remote(1, 0x3050, 1);
        SoundDriver_Remote(1, 0x3030, 1);
        sound_stream_active = 0;
    }
    SoundDriver_SetStreamSector(1, voice_adx_file_info[0] + voice_adx_sector_table[table_row][table_col], 0x10000);
    sound_stream_active = 1;
}
