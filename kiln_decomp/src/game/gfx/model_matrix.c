/* Model world/view matrix builders, Euler matrix construction, and 3x3 VU0 multiply. */
#include "gfx/model_matrix.h"
#include "core/game.h"
#include "../eeregs.h"
#include "math/vu0.h"
#include <math.h>
#include <string.h>

void ModelXform_BuildPlanarMatrix(ModelInstance *inst) {
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;

    memset(offset, 0, sizeof(offset));
    offset[2] = 16.0f;
    sceVu0RotMatrixX(mat, identity_matrix, WRAP_ANGLE(inst->rot[0]));
    sceVu0RotMatrixZ(mat, mat, WRAP_ANGLE(inst->rot[2]));
    mat[1][0] = mat[1][1] = mat[1][2] = mat[1][3] = 0.0f;
    sceVu0RotMatrixX(mat, mat, -1.5707964f);
    sceVu0TransMatrix(mat, mat, offset);
    Matrix_Multiply(inst->view_mat, hud_view_matrix, mat);
}

void ModelXform_BuildShadowViewMatrix(ModelInstance *inst) {
    sceVu0FMATRIX mat;

    sceVu0CopyMatrix(mat, identity_matrix);
    mat[0][0] *= inst->scale[0];
    mat[1][1] *= inst->scale[1];
    mat[2][2] *= inst->scale[2];
    sceVu0RotMatrixX(inst->world_mat, mat, WRAP_ANGLE(inst->rot[0]));
    sceVu0RotMatrixY(inst->world_mat, inst->world_mat, WRAP_ANGLE(inst->rot[1]));
    sceVu0RotMatrixZ(inst->world_mat, inst->world_mat, WRAP_ANGLE(inst->rot[2]));
    sceVu0TransMatrix(inst->world_mat, inst->world_mat, inst->pos);
    sceVu0CopyMatrix(mat, inst->world_mat);
    mat[1][1] = mat[1][3] = 0.0f;
    mat[1][2] = mat[1][0] = -0.707f;
    Matrix_Multiply(inst->view_mat, world_view_matrix, mat);
}

void ModelXform_BuildXyzViewMatrix(ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot,
                                   sceVu0FVECTOR scale) {
    sceVu0FVECTOR *spr_mat = (sceVu0FVECTOR *)EE_SPR_BASE;

    sceVu0CopyMatrix(spr_mat, identity_matrix);
    spr_mat[0][0] *= scale[0];
    spr_mat[1][1] *= scale[1];
    spr_mat[2][2] *= scale[2];
    sceVu0RotMatrixX(spr_mat, spr_mat, WRAP_ANGLE(rot[0]));
    sceVu0RotMatrixY(spr_mat, spr_mat, WRAP_ANGLE(rot[1]));
    sceVu0RotMatrixZ(spr_mat, spr_mat, WRAP_ANGLE(rot[2]));
    sceVu0TransMatrix(inst->world_mat, spr_mat, pos);
    Matrix_Multiply(inst->view_mat, world_view_matrix, inst->world_mat);
}

void ModelXform_BuildZyxViewMatrix(ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot,
                                   sceVu0FVECTOR scale) {
    sceVu0FVECTOR *spr_mat = (sceVu0FVECTOR *)EE_SPR_BASE;

    sceVu0CopyMatrix(spr_mat, identity_matrix);
    spr_mat[0][0] *= scale[0];
    spr_mat[1][1] *= scale[1];
    spr_mat[2][2] *= scale[2];
    sceVu0RotMatrixZ(spr_mat, spr_mat, WRAP_ANGLE(rot[2]));
    sceVu0RotMatrixY(spr_mat, spr_mat, WRAP_ANGLE(rot[1]));
    sceVu0RotMatrixX(spr_mat, spr_mat, WRAP_ANGLE(rot[0]));
    sceVu0TransMatrix(inst->world_mat, spr_mat, pos);
    Matrix_Multiply(inst->view_mat, world_view_matrix, inst->world_mat);
}

void ModelXform_BuildWorldMatrixScaled(ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot,
                                       sceVu0FVECTOR scale) {
    sceVu0FVECTOR *spr_mat = (sceVu0FVECTOR *)EE_SPR_BASE;

    if (inst->flags2 & 0x4) {
        sceVu0CopyMatrix(spr_mat, model_unit_scale_matrix);
        spr_mat[0][0] *= scale[0];
        spr_mat[1][1] *= scale[1];
        spr_mat[2][2] *= scale[2];
        sceVu0RotMatrixZ(spr_mat, spr_mat, WRAP_ANGLE(inst->rot[2]));
        Matrix_Multiply(spr_mat, &player_render_work, spr_mat);
        sceVu0TransMatrix(inst->world_mat, spr_mat, inst->pos);
    } else {
        sceVu0CopyMatrix(spr_mat, model_unit_scale_matrix);
        spr_mat[0][0] *= scale[0];
        spr_mat[1][1] *= scale[1];
        spr_mat[2][2] *= scale[2];
        sceVu0RotMatrixX(spr_mat, spr_mat, WRAP_ANGLE(rot[0]));
        sceVu0RotMatrixY(spr_mat, spr_mat, WRAP_ANGLE(rot[1]));
        sceVu0RotMatrixZ(spr_mat, spr_mat, WRAP_ANGLE(rot[2]));
        sceVu0TransMatrix(inst->world_mat, spr_mat, pos);
    }
}

void ModelXform_BuildBillboardViewMatrix(ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot,
                                         sceVu0FVECTOR scale) {
    sceVu0FVECTOR *spr_mat = (sceVu0FVECTOR *)EE_SPR_BASE;

    sceVu0CopyMatrix(spr_mat, identity_matrix);
    spr_mat[0][0] *= scale[0];
    spr_mat[1][1] *= scale[1];
    sceVu0RotMatrixZ(spr_mat, spr_mat, WRAP_ANGLE(rot[2]));
    Matrix_Multiply(spr_mat, &player_render_work, spr_mat);
    sceVu0TransMatrix(inst->world_mat, spr_mat, pos);
    Matrix_Multiply(inst->view_mat, world_view_matrix, inst->world_mat);
}

void ModelXform_BuildSkyBillboardMatrix(ModelInstance *inst, sceVu0FVECTOR rot, sceVu0FVECTOR scale) {
    sceVu0FVECTOR pos = { 0.0f, -160000.0f, 32768.0f, 1.0f };
    sceVu0FVECTOR *spr_mat = (sceVu0FVECTOR *)EE_SPR_BASE;

    sceVu0CopyMatrix(spr_mat, identity_matrix);
    spr_mat[0][0] *= scale[0];
    spr_mat[1][1] *= scale[1];
    spr_mat[2][2] = -1.0f;
    sceVu0RotMatrixZ(spr_mat, spr_mat, WRAP_ANGLE(rot[2]));
    pos[1] += pos[2] * sinf(game_camera_rot[0]);
    sceVu0TransMatrix(inst->world_mat, spr_mat, pos);
    Matrix_Multiply(inst->view_mat, screen_view_matrix, inst->world_mat);
}

void Matrix_BuildEulerZyx(sceVu0FMATRIX out_mat, sceVu0FVECTOR rot) {
    f32 cos_x = cosf(WRAP_ANGLE(rot[0]));
    f32 sin_x = sinf(WRAP_ANGLE(rot[0]));
    f32 cos_y = cosf(WRAP_ANGLE(rot[1]));
    f32 sin_y = sinf(WRAP_ANGLE(rot[1]));
    f32 cos_z = cosf(WRAP_ANGLE(rot[2]));
    f32 sin_z = sinf(WRAP_ANGLE(rot[2]));

    sceVu0CopyMatrix(out_mat, identity_matrix);
    out_mat[2][2] = (cos_x * cos_y * cos_z) - (sin_y * sin_z);
    out_mat[2][0] = (-cos_x * cos_y * sin_z) - (sin_y * cos_z);
    out_mat[2][1] = sin_x * cos_y;
    out_mat[0][2] = (cos_x * sin_y * cos_z) + (cos_y * sin_z);
    out_mat[0][0] = (-cos_x * sin_y * sin_z) + (cos_y * cos_z);
    out_mat[0][1] = sin_x * sin_y;
    out_mat[1][2] = -sin_x * cos_z;
    out_mat[1][1] = cos_x;
    out_mat[1][0] = sin_x * sin_z;
}

void Matrix_Multiply3x3(sceVu0FMATRIX dst, sceVu0FMATRIX lhs, sceVu0FMATRIX rhs) {
#ifdef __mips__
    er_hw_mat3x3_mul(dst, lhs, rhs);
#else
    f32 work[3][4];
    s32 row;
    s32 col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            work[row][col] = lhs[0][col] * rhs[row][0]
                + lhs[1][col] * rhs[row][1]
                + lhs[2][col] * rhs[row][2];
        }
        work[row][3] = rhs[row][3];
    }
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 4; col++) {
            dst[row][col] = work[row][col];
        }
    }
#endif
}
