/* Boot-time IOP module loading and disc archive initialization for Eternal Ring. */
#ifndef CORE_IOP_BOOT_H
#define CORE_IOP_BOOT_H

#include "common.h"
#include <stdio.h>

#define SCE_CD_DVD 2

extern void save_card_b_cd_init(void);
extern void sceSifInitRpc(s32 mode);
extern s32 sceCdMmode(s32 media);
extern s32 sceSifRebootIop(const char *image_path);
extern s32 sceSifSyncIop(void);
extern s32 sceFsReset(void);
extern s32 sceSifLoadModule(const char *path, s32 args_size, const char *args);
void Boot_InitIopAndModules(void);

#endif
