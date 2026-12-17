/* Particle rotation inversion init and noop callbacks (0x00159800 - 0x0015982F). */
#include "common.h"
#include "enemy/enemy_w34_i.h"

void enemy_w34_i_noop_c(void) {
}

void enemy_w34_i_neg_rot_init(EnemyW34IParticle *particle) {
    particle->active = 0;
    particle->timer = particle->duration;
    particle->rot[0] = -particle->rot[0];
}

void enemy_w34_i_noop_d(void) {
}
