/* CD archive polling and memory card initialization. */
#include "common.h"
#include "ui/ui_ops.h"

/* Polls CDVD transfer completion without blocking. */
s32 CdArchive_PollSync(void) {
    return sceCdSync(1);
}

/* Advances an active CD archive read and retries on drive errors. */
s32 CdArchive_UpdateRead(void) {
    if (cd_archive_state.active_entry != 0) {
        if (CdArchive_PollSync() == 0) {
            if (sceCdGetError() == 0) {
                cd_archive_state.last_completed = cd_archive_state.active_entry;
                cd_archive_state.sector_count = 0;
                cd_archive_state.active_entry = 0;
                FlushCache(0);
            } else {
                while (save_cd_read_entry(cd_archive_state.active_entry - 1,
                                     cd_archive_state.read_buf,
                                     cd_archive_state.sector_count,
                                     0) == 0) {
                }
            }
        }
    }
    return 0;
}

/* Blocks until the current CD archive read finishes. */
void CdArchive_WaitAll(void) {
    while (cd_archive_state.active_entry != 0) {
        CdArchive_UpdateRead();
    }
}

/* Resets memory card save work state for the specified port and mode. */
void McSave_InitWork(s32 port, s32 mode) {
    Memory_ZeroWords(&mc_save_work, 0x140);
    mc_save_work.port = port;
    mc_save_work.mode = mode;
    mc_save_work.frame_counter = 0;
}
