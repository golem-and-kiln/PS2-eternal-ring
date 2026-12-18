/* Particle inverse-matrix direction and color fade init (0x00159B20 - 0x00159C6F). */
#include "common.h"
#include "enemy/enemy_w34_i.h"
#include "math/vu0.h"
#include <string.h>

void enemy_w34_i_matrix_fade_init(EnemyW34IParticle *particle) {
    sceVu0FMATRIX inv_mat;
    f32 dir[4];
    s32 angle_idx;
    f32 fade_frames;

    memset(dir, 0, sizeof(dir));
    dir[2] = 0.0f;
    particle->timer = particle->duration;
    dir[3] = 0.0f;
    angle_idx = (s32)((particle->rot[2] * 4096.0f) / TWO_PI) & 0xFFF;
    dir[1] = sin_cos_table[angle_idx];
    dir[0] = sin_cos_table[angle_idx + 0x400];
    particle->angle_idx = angle_idx;
    sceVu0InversMatrix(inv_mat, view_proj_matrix_a);
    Vector_ApplyMatrix(dir, inv_mat, dir);
    fade_frames = (f32)(particle->duration - particle->fade_start);
    particle->active = 1;
    particle->work.fade.vel[0] = dir[0];
    particle->work.fade.vel[1] = dir[1];
    particle->work.fade.vel[2] = dir[2];
    particle->work.fade.color_step[0] = (particle->work.fade.color_step[0] - particle->color[0]) / fade_frames;
    particle->work.fade.color_step[1] = (particle->work.fade.color_step[1] - particle->color[1]) / fade_frames;
    particle->work.fade.color_step[2] = (particle->work.fade.color_step[2] - particle->color[2]) / fade_frames;
}
