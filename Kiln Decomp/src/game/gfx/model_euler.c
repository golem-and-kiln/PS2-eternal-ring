/* Model part and instance Euler rotation world-matrix builders. */
#include "gfx/model_matrix.h"
#include "core/game.h"
#include "math/vu0.h"

void ModelXform_BuildPartMatrix(void *unused, ModelPartNode *part, sceVu0FMATRIX out_mat) {
    (void)unused;
    sceVu0RotMatrixX(out_mat, identity_matrix, WRAP_ANGLE(part->rot[0]));
    sceVu0RotMatrixZ(out_mat, out_mat, WRAP_ANGLE(part->rot[2]));
    sceVu0RotMatrixY(out_mat, out_mat, WRAP_ANGLE(part->rot[1]));
    sceVu0TransMatrix(out_mat, out_mat, part->pos);
}

void ModelXform_BuildInstanceMatrix(ModelInstance *inst) {
    if (!(inst->flags2 & 0x4)) {
        sceVu0RotMatrixX(inst->world_mat, identity_matrix, WRAP_ANGLE(inst->rot[0]));
        sceVu0RotMatrixY(inst->world_mat, inst->world_mat, WRAP_ANGLE(inst->rot[1]));
        sceVu0RotMatrixZ(inst->world_mat, inst->world_mat, WRAP_ANGLE(inst->rot[2]));
        sceVu0TransMatrix(inst->world_mat, inst->world_mat, inst->pos);
    } else {
        sceVu0RotMatrixZ(inst->world_mat, identity_matrix, WRAP_ANGLE(inst->rot[2]));
        Matrix_Multiply(inst->world_mat, &player_render_work, inst->world_mat);
        sceVu0TransMatrix(inst->world_mat, inst->world_mat, inst->pos);
    }
}
