/* Directional lighting matrix scaling helper. */
#ifndef ER_GFX_LIGHT_MATRIX_H
#define ER_GFX_LIGHT_MATRIX_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    u8 pad00[0xB0]; /* 0x00 */
    f32 scale_x;    /* 0xB0 */
    f32 scale_y;    /* 0xB4 */
    f32 scale_z;    /* 0xB8 */
} LightScaleParams;

void LightMatrix_BuildScaled(LightScaleParams *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);

extern sceVu0FMATRIX model_light_dir_matrix;
extern sceVu0FMATRIX entity_color_matrix;

#endif