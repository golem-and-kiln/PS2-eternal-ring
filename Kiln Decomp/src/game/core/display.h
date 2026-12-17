/* Core display double-buffer swapping and GS GIF DMA transfer helpers. */
#ifndef ER_CORE_DISPLAY_H
#define ER_CORE_DISPLAY_H

#include "common.h"
#include <libgraph.h>

typedef struct {
    u32 pad00;          /* 0x00 */
    u16 active_slots;   /* 0x04 */
    u16 pad06;          /* 0x06 */
    u32 pad08[0x32];    /* 0x08 */
    s32 fog_red;        /* 0xD0 */
    s32 fog_green;      /* 0xD4 */
    s32 fog_blue;       /* 0xD8 */
    u8 padDC[0x06];     /* 0xDC */
    u8 profile_display; /* 0xE2 */
    u8 padE3;           /* 0xE3 */
} DisplayPerfControl;

extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern u8 gif_dma_ret_tag[];
extern s32 context1_buffer_half;
extern s32 context2_buffer_half;
extern DisplayPerfControl *stage_control;
extern s32 vsync_even_field;

extern void tex_ops_a_load_vram_half(s32 phase);

void Display_SwapMainBuffer(void);
void Display_SwapBuffers(void);
void GifDma_SendSprChain(u32 addr, u32 qwc);
void GifDma_SendNormal(u32 addr, u32 qwc);
void GifDma_SendChainWithTag(u32 addr, u32 qwc);

#endif
