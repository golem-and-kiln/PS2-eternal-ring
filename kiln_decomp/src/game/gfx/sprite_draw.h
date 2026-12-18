/* Fullscreen GS sprite overlay draw wrappers. */
#ifndef ER_GFX_SPRITE_DRAW_H
#define ER_GFX_SPRITE_DRAW_H

#include "common.h"

typedef struct {
    s32 pos_x; /* 0x00 */
    s32 pos_y; /* 0x04 */
    s32 pos_z; /* 0x08 */
    s32 pad;   /* 0x0C */
} SpriteVertex;

void Sprite_DrawFullscreenQuad(s32 red, s32 green, s32 blue, s32 alpha);
void Sprite_DrawFullscreenOverlayBoth(s32 red, s32 green, s32 blue, s32 alpha);

#endif