/* Batch screen-space vertex projection helper. */
#ifndef ER_GFX_GFX_W29_H_H
#define ER_GFX_GFX_W29_H_H

#include "common.h"
#include <libvu0.h>

extern void Vu0_ProjectToScreen(void *screen, void *point);
extern void Vu0_ProjectToScreen3(void *screen0, void *screen1, void *screen2, void *point0, void *point1, void *point2);

void gfx_w29_h_project_vertices(sceVu0FVECTOR *dst, sceVu0FVECTOR *src, s32 count);

#endif
