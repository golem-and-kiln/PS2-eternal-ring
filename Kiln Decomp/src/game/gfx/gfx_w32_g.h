/* Framebuffer GS textured-sprite copy helpers. */
#ifndef ER_GFX_GFX_W32_G_H
#define ER_GFX_GFX_W32_G_H

#include "common.h"

typedef struct {
    u64 nloop : 15;
    u64 eop : 1;
    u64 pad1 : 30;
    u64 pre : 1;
    u64 prim : 11;
    u64 flg : 2;
    u64 nreg : 4;
    u64 regs0 : 4;
    u64 regs1 : 60;
} GfxW32GGifTag;

typedef struct {
    GfxW32GGifTag tag;
    u32 data[128];
} GfxW32GGifPacket;

extern void FlushCache(s32 mode);

void gfx_w32_g_copy_vram_1_to_0(void);
void gfx_w32_g_copy_vram_0_to_1(void);

#endif
