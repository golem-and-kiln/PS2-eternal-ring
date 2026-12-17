/* Wyvern boss breath spell spawn helper (0x001575D8 - 0x001576C3). */
#include "common.h"
#include "enemy/enemy_w46_d.h"

void enemy_w46_d_wyvern_spawn_breath(EnemyW46DCtrl *ctrl, EnemyW46DActor *actor) {
    sceVu0FMATRIX rot_mat;
    f32 local_offset[4];
    f32 spawn_pos[4];
    f32 dir[4];

    entity_act_h_rot_matrix_x(rot_mat, actor->model->bones[40].mat,
                              ((enemy_wyvern_tail_pitch_deg * PI) / 180.0f) * ctrl->speed_scale * enemy_wyvern_breath_pitch_scale);
    local_offset[0] = 0.0f;
    local_offset[1] = enemy_wyvern_breath_offset_y;
    local_offset[2] = -enemy_wyvern_breath_offset_z;
    local_offset[3] = 0.0f;
    Vector_ApplyMatrix(spawn_pos, actor->model->bones[40].mat, local_offset);
    Vector_Add(spawn_pos, actor->model->bones[40].mat[3], spawn_pos);
    Vector_Scale(dir, rot_mat[2], -1.0f);
    entity_w30_e_spawn_spell_dir(ctrl, 0x9A, 1, spawn_pos, dir);
}
