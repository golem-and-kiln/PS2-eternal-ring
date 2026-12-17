/* Particle burst, rise, and orbit callbacks (0x00159188 - 0x00159573). */
#include "common.h"
#include "enemy/enemy_w34_i.h"
#include "math/vu0.h"
#include <math.h>
#include <stdlib.h>

void enemy_w34_i_burst_init_b(EnemyW34IParticle *particle) {
    EnemyW34IColorVec default_color = enemy_particle_default_color;
    f32 target_scale;

    particle->timer = 0x3C;
    Vector_Copy(particle->color, default_color.vec);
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

void enemy_w34_i_noop_a(void) {
}

void enemy_w34_i_rise_init(EnemyW34IParticle *particle) {
    EnemyW34IColorVec default_color = enemy_particle_default_color;

    particle->timer = 0x3C;
    Vector_Copy(particle->color, default_color.vec);
    particle->active = 1;
}

void enemy_w34_i_rise_update(EnemyW34IParticle *particle) {
    f32 next_scale;
    f32 next_color;

    particle->pos[1] -= 64.0f;
    next_scale = particle->scale[2] + 0.2f;
    next_color = particle->color[2] - 2.0f;
    particle->scale[2] = next_scale;
    particle->scale[1] = next_scale;
    particle->scale[0] = next_scale;
    particle->color[2] = next_color;
    particle->color[1] = next_color;
    particle->color[0] = next_color;
}

void enemy_w34_i_orbit_init(EnemyW34IParticle *particle) {
    EnemyW34IColorVec default_color = enemy_particle_default_color;

    particle->timer = (u32)(((particle->rot[0] * (f32)rand()) * RAND_SCALE) * 30.0 + 50.0);
    particle->rot[1] += HALF_PI;
    particle->duration = (s32)(((particle->rot[0] * (f32)rand()) * RAND_SCALE) * 20.0 + 20.0);
    particle->work.motion.speed = -50.0f;
    particle->work.motion.rot_speed = (f32)(((particle->rot[0] * (f32)rand()) * RAND_SCALE) * 60.0 + 15.0);
    particle->work.motion.cos_pitch = particle->rot[1];
    particle->work.motion.sin_pitch = (f32)rand() * RAND_SCALE;
    Vector_Copy(particle->color, default_color.vec);
    particle->active = 0;
}

void enemy_w34_i_orbit_update(EnemyW34IParticle *particle) {
    s32 step;
    f32 next_angle;
    f32 wrapped_angle;
    f32 cos_angle;
    f32 radius;

    step = particle->duration + 2;
    if ((particle->timer & 7) != 0) {
        step = particle->duration;
    }
    particle->duration = step;
    next_angle = particle->rot[0] + (TWO_PI / (f32)step);
    particle->rot[0] = next_angle;
    wrapped_angle = next_angle - ((next_angle > PI) ? TWO_PI : ((next_angle < -PI) ? -TWO_PI : 0.0f));
    particle->rot[0] = wrapped_angle;
    cos_angle = cosf(wrapped_angle);
    particle->work.motion.accel = cos_angle;
    radius = particle->work.motion.rot_speed * (cos_angle + 1.0f);
    particle->pos[0] += radius * sinf(particle->work.motion.cos_pitch);
    particle->pos[1] -= sinf(particle->rot[0]) * 64.0f;
    particle->pos[2] += (particle->work.motion.rot_speed * (particle->work.motion.accel + 1.0f)) * cosf(particle->work.motion.cos_pitch);
}
