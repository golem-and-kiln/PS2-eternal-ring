/* Batch screen-space vertex projection helper. */
#include "common.h"
#include "gfx/gfx_w29_h.h"
#include "hw/vu0_intrinsics.h"

void gfx_w29_h_project_vertices(sceVu0FVECTOR *dst, sceVu0FVECTOR *src, s32 count) {
    s32 batch;
    s32 rem;

    batch = count / 3;
    do {
er_hw_prefetch_30(src);
        Vu0_ProjectToScreen3(dst, dst + 1, dst + 2, src, src + 1, src + 2);
        dst += 3;
        batch--;
        src += 3;
    } while (batch != 0);

    rem = count % 3;
    if (rem != 0) {
        batch = rem - 1;
        do {
            Vu0_ProjectToScreen(dst, src);
            dst++;
            batch--;
            src++;
        } while (batch != -1);
    }
}
