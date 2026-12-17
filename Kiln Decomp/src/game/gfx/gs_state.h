/* GS register state packet submission helpers. */
#ifndef ER_GFX_GS_STATE_H
#define ER_GFX_GS_STATE_H

#include "common.h"

void GsState_SetTexA(s32 ta0, s32 aem, s32 ta1);
void GsState_SetFogColor(s32 red, s32 green, s32 blue);

extern u32 gs_state_texa_dma_buf[];
extern u32 gfx_gs_fogcol_packet[];

#endif