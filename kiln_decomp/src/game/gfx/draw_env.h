/* Screen GS draw environment switching. */
#ifndef ER_GFX_DRAW_ENV_H
#define ER_GFX_DRAW_ENV_H

#include "common.h"
#include "gfx/packet.h"
#include <libgraph.h>

void DrawEnv_PutScreen(void);

extern int context1_buffer_half;
extern sceGsDBuff game_dbuff;

#endif
