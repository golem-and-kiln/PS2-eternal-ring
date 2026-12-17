/* VIF1 DMA part submission helper. */
#ifndef ER_GFX_GFX_W28_H_H
#define ER_GFX_GFX_W28_H_H

#include "common.h"

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    u8 matrix[0x40]; /* 0x10 */
    u8 pad_50[0x9C]; /* 0x50 */
    u32 vif_call;    /* 0xEC */
} GfxW28HPartHeader;

typedef struct {
    u32 pad_00;             /* 0x00 */
    GfxW28HPartHeader *hdr; /* 0x04 */
    u8 pad_08[0x38];        /* 0x08 */
    f32 vec_40[4];          /* 0x40 */
} GfxW28HPartDraw;

extern void FlushCache(s32 mode);

void gfx_w28_h_send_vif1_part(GfxW28HPartDraw *part);

#endif
