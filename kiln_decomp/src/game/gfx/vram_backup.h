/* GS VRAM texture page save and restore DMA/GIF transfers. */
#ifndef GFX_VRAM_BACKUP_H
#define GFX_VRAM_BACKUP_H

#include "common.h"

#define VRAM_PAGE_PRIMARY_ADDR     0x2640
#define VRAM_PAGE_SECONDARY_ADDR   0x3C40
#define VRAM_PAGE_BUF_WIDTH        4
#define VRAM_PAGE_WIDTH            256
#define VRAM_PAGE_PRIMARY_HEIGHT   128
#define VRAM_PAGE_SECONDARY_HEIGHT 64
#define VRAM_PSMCT32               0

typedef struct VramGsStoreImage {
    Uint128 packet[7];
} VramGsStoreImage;

typedef struct VramGsLoadImage {
    Uint128 packet[6];
} VramGsLoadImage;

extern u8 model_proj_vert_buf[];
extern u8 model_lit_color_buf[];

extern void FlushCache(s32 mode);
extern void sceGsSetDefStoreImage(
    VramGsStoreImage *transfer,
    s16 vram_addr,
    s16 buf_width,
    s16 pixel_mode,
    s16 origin_x,
    s16 origin_y,
    s16 width,
    s16 height);
extern s32 sceGsExecStoreImage(VramGsStoreImage *transfer, void *dst);
extern void sceGsSetDefLoadImage(
    VramGsLoadImage *transfer,
    s16 vram_addr,
    s16 buf_width,
    s16 pixel_mode,
    s16 origin_x,
    s16 origin_y,
    s16 width,
    s16 height);
extern s32 sceGsExecLoadImage(VramGsLoadImage *transfer, const void *src);

void Vram_SaveTexturePages(void);
void Vram_RestoreTexturePages(void);

#endif
