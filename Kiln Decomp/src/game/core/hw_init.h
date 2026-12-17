/* Top-level hardware and disc archive startup sequence for Eternal Ring. */
#ifndef CORE_HW_INIT_H
#define CORE_HW_INIT_H

#include "common.h"

#define GS_MODE_INTERLACE_ON 1
#define GS_MODE_NTSC         2
#define GS_MODE_FRAME        1

extern u32 cd_archive_state[];
extern u8 cd_archive_entries[];

extern s32 save_card_b_cd_search_file(const char *archive_path);
extern void save_card_b_cd_read_header(u32 start_sector, void *header_buf);

extern s32 sceMcInit(void);
extern void sceDevVif0Reset(void);
extern s32 sceDevVu0Reset(void);
extern void sceDevVif1Reset(void);
extern s32 sceDevVu1Reset(void);
extern s32 sceDmaReset(s32 mode);
extern void sceGsResetPath(void);
extern void sceGsResetGraph(s16 mode, s16 interlace, s16 out_mode, s16 frame_mode);
extern s32 sceSdRemoteInit(void);
extern void sceSifInitIopHeap(void);

void Boot_InitHardware(void);

#endif
