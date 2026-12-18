/* Particle spray init and noop callback (0x00159748 - 0x001597CF). */
#include "common.h"
#include "enemy/enemy_w34_i.h"
#include <math.h>

void enemy_w34_i_spray_init_b(EnemyW34IParticle *particle) {
    f32 target_scale;

    particle->timer = 0x3C;
    particle->work.motion.speed = particle->scale[0];
    particle->work.motion.accel = particle->scale[1];
    particle->work.motion.rot_speed = particle->rot[2];
    particle->work.motion.cos_pitch = cosf(particle->rot[0]);
    particle->work.motion.sin_pitch = sinf(particle->rot[0]);
    particle->work.motion.cos_yaw = cosf(particle->rot[1]);
    particle->work.motion.sin_yaw = sinf(particle->rot[1]);
    target_scale = particle->scale[2];
    particle->active = 0;
    particle->scale[1] = target_scale;
    particle->scale[0] = target_scale;
}

void enemy_w34_i_noop_b(void) {
}
