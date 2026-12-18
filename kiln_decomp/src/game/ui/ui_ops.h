/* CD archive streaming and memory card save/load operations. */
#ifndef UI_UI_OPS_H
#define UI_UI_OPS_H

#include "common.h"
#include "core/memory.h"
#include "libcdvd.h"
#include "libmc.h"

typedef struct {
    u32 offset;  /* 0x00 */
    u32 sectors; /* 0x04 */
} CdArchiveEntry;

typedef struct {
    u32 base_lsn;         /* 0x00 */
    u8 pad_04[0x1C];      /* 0x04 */
    sceCdRMode read_mode; /* 0x20 */
    s32 active_entry;     /* 0x24 */
    s32 sector_count;     /* 0x28 */
    s32 last_completed;   /* 0x2C */
    void *read_buf;       /* 0x30 */
} CdArchiveState;

typedef struct {
    s32 frame_counter;        /* 0x000 */
    s32 mc_state;             /* 0x004 */
    s32 sync_result;          /* 0x008 */
    s32 pad_0C;               /* 0x00C */
    s32 current_op;           /* 0x010 */
    s32 card_type;            /* 0x014 */
    s32 free_blocks;          /* 0x018 */
    s32 port;                 /* 0x01C */
    s32 slot;                 /* 0x020 */
    s32 sync_cmd;             /* 0x024 */
    s32 sync_done;            /* 0x028 */
    s32 format_status;        /* 0x02C */
    s32 file_count;           /* 0x030 */
    s32 info_checked;         /* 0x034 */
    s32 active_slot;          /* 0x038 */
    s32 sub_step;             /* 0x03C */
    sceMcTblGetDir dir[8];    /* 0x040 */
    u8 slot_headers[8][0x44]; /* 0x240 */
    s32 slot_to_dir[8];       /* 0x460 */
    s32 dir_to_slot[8];       /* 0x480 */
    s32 mc_fd;                /* 0x4A0 */
    s32 pending_op;           /* 0x4A4 */
    s32 mode;                 /* 0x4A8 */
    s32 loaded_count;         /* 0x4AC */
    s32 total_to_load;        /* 0x4B0 */
    u8 slot_has_data[2];      /* 0x4B4 */
    u16 op_seq;               /* 0x4B6 */
    s32 card_free_kb[2];      /* 0x4B8 */
    s32 card_format;          /* 0x4C0 */
    u8 pad_4C4[0x3C];         /* 0x4C4 */
} McSaveWork;

extern CdArchiveState cd_archive_state;
extern CdArchiveEntry cd_archive_entries[];
extern McSaveWork mc_save_work;
extern u8 mc_save_dir_pattern_str[];

extern void FlushCache(s32 mode);
/* match: save_cd_read_entry returns s32 busy status (boot_data.c/texture_upload.c ignore return) */
extern s32 save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);

s32 CdArchive_PollSync(void);
s32 CdArchive_UpdateRead(void);
void CdArchive_WaitAll(void);
void McSave_InitWork(s32 port, s32 mode);
s32 McSave_RequestCardInfo(void);
s32 McSave_RequestDir(void);
void McSave_Noop(void);
s32 McSave_OpenWriteFile(char *path);
s32 McSave_OpenReadFile(char *path);
s32 McSave_WriteFile(void *buf, s32 size);
s32 McSave_ReadFile(void *buf, s32 size);
s32 McSave_CloseFile(void);
s32 McSave_FormatCard(void);

#endif
