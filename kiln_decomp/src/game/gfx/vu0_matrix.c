/* Scratchpad VU0 non-translating matrix transform helper. */
#include "common.h"
#include "math/vu0.h"
#include "../eeregs.h"
#include <libvu0.h>

void Vu0_ApplyMatrixNoTranslate(sceVu0FVECTOR dst, sceVu0FMATRIX mat, sceVu0FVECTOR vec) {
    sceVu0FVECTOR *spr_mat = (sceVu0FVECTOR *)EE_SPR_BASE;

    sceVu0CopyMatrix(spr_mat, mat);
    spr_mat[3][0] = 0.0f;
    spr_mat[3][1] = 0.0f;
    spr_mat[3][2] = 0.0f;
    Vector_ApplyMatrix(dst, spr_mat, vec);
}