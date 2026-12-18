/* Fullscreen backdrop sky, horizon band, and depth-layered fog sprite drawers. */
#ifndef ER_GFX_BACKDROP_QUAD_H
#define ER_GFX_BACKDROP_QUAD_H

#include "common.h"

void Backdrop_DrawSkyQuad(void);
void Backdrop_DrawHorizonBand(void);
void Backdrop_DrawDepthFogLayers(void);

extern f32 gfx_stage_cam_angles[];

#endif
