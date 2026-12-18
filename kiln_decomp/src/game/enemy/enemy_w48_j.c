/* Particle scatter position init (0x00158DF8 - 0x00158F13). */
#include "common.h"
#include "enemy/enemy_w48_j.h"
#include "math/vu0.h"
#include <stdlib.h>

void enemy_w48_j_scatter_init(EnemyW48JParticle *particle) {
    EnemyW48JColorVec default_color = enemy_particle_default_color;

    particle->work.origin[0] = particle->pos[0];
    particle->work.origin[1] = particle->pos[1];
    particle->work.origin[2] = particle->pos[2];
    particle->pos[0] += particle->rot[0] - (((2.0f * particle->rot[0]) * (f32)rand()) * RAND_SCALE);
    particle->pos[1] += particle->rot[1] - (((2.0f * particle->rot[1]) * (f32)rand()) * RAND_SCALE);
    particle->pos[2] += particle->rot[2] - (((2.0f * particle->rot[2]) * (f32)rand()) * RAND_SCALE);
    particle->pos[3] = 1.0f;
    particle->rot[0] = 0.0f;
    particle->rot[1] = 0.0f;
    particle->rot[2] = 0.0f;
    particle->rot[3] = 1.0f;
    particle->timer = 0x3C;
    particle->active = 1;
    Vector_Copy(particle->color, default_color.vec);
}
