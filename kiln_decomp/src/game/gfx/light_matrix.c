/* Directional lighting matrix scaling helper. */
#include "gfx/light_matrix.h"

void LightMatrix_BuildScaled(LightScaleParams *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color) {
    sceVu0CopyMatrix(out_light, model_light_dir_matrix);
    sceVu0DivVectorXYZ(out_light[0], out_light[0], params->scale_x);
    sceVu0DivVectorXYZ(out_light[1], out_light[1], params->scale_y);
    sceVu0DivVectorXYZ(out_light[2], out_light[2], params->scale_z);
    sceVu0CopyMatrix(out_color, entity_color_matrix);
}