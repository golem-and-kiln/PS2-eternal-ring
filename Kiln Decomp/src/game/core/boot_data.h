/* Boot-time subsystem initialization and common data archive loading. */
#ifndef ER_CORE_BOOT_DATA_H
#define ER_CORE_BOOT_DATA_H

#include "common.h"

typedef struct {
    s32 total_size;  /* 0x00 */
    s32 entry_count; /* 0x04 */
    u32 pad08[2];    /* 0x08 */
} CommonArchiveHeader;

typedef struct {
    s32 id;     /* 0x00 */
    s32 offset; /* 0x04 */
    s32 size;   /* 0x08 */
    s32 pad0C;  /* 0x0C */
} CommonArchiveEntry;

void Boot_InitSubsystems(void);
void Boot_LoadCommonArchive(u8 *archive_buf);

extern u8 common_archive_buf[];
extern u8 *common_archive_ptr;
extern u8 *item_info_table;
extern u8 *enemy_def_table;
extern u8 *spell_entry_table;
extern u8 *spell_def_table;
extern u8 *magic_info_table;
extern u8 *ring_info_table;

#endif
