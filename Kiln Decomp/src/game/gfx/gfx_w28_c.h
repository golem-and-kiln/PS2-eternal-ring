/* Screen center flash quad submission helper. */
#ifndef ER_GFX_GFX_W28_C_H
#define ER_GFX_GFX_W28_C_H

#include "common.h"

typedef struct {
    s32 pos_x; /* 0x00 */
    s32 pos_y; /* 0x04 */
    s32 pos_z; /* 0x08 */
    s32 pad;   /* 0x0C */
} GfxW28CSpriteVertex;

extern void core_draw_flat_screen_prim(s32 *color, GfxW28CSpriteVertex *verts, u32 prim);

void gfx_w28_c_draw_center_flash_quad(void);

#endif
