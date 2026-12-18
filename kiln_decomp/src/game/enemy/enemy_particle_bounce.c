/* Enemy meteor-impact, scale-pulse, bouncing fade, and trig-velocity particle callbacks. */
#include "common.h"
#include "enemy/enemy_particle_bounce.h"
#include <math.h>
#include <stdlib.h>

static void enemy_particle_step_bounce_physics(EnemyBounceParticle *particle) {
    f32 vel_y = particle->vel[1];
    f32 shrink = particle->shrink_rate;
    f32 floor_y;
    s32 i;

    particle->pos[1] -= vel_y;
    particle->vel[1] = vel_y - 0.294f;
    particle->pos[0] -= particle->vel[0];
    particle->pos[2] -= particle->vel[2];

    for (i = 0; i < 3; i++) {
        if ((particle->scale[i] - shrink) > 0.0) {
            particle->scale[i] -= shrink;
        }
    }

    floor_y = (f32)particle->fade_start;
    if (particle->pos[1] > floor_y) {
        particle->vel[0] *= 0.5f;
        particle->vel[2] *= 0.5f;
        particle->vel[1] *= -0.25f;
        particle->pos[1] = floor_y;
        if (particle->step_count < particle->max_bounces) {
            particle->timer = (u32)particle->hold_len;
            particle->step_count += 1;
        }
    } else if (particle->step_count < particle->max_bounces) {
        particle->timer = (u32)(particle->hold_len + 1);
    }
}

void enemy_particle_meteor_impact_update(EnemyBounceParticle *particle) {
    f32 vel_y = particle->vel[1];
    f32 floor_y = (f32)particle->fade_start;
    f32 next_y = particle->pos[1] - vel_y;
    s32 i;

    particle->vel[1] = vel_y - 0.294f;
    particle->step_count += 1;
    particle->pos[0] -= particle->vel[0];
    particle->pos[2] -= particle->vel[2];
    particle->pos[1] = next_y;

    if (next_y > floor_y) {
        f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        EnemyBounceVec4 spawn_scale = mapobj_unit_vec4;
        EnemyBounceVec4 spawn_color = enemy_particle_default_color;
        s32 dust_life;

        particle->timer = 1;
        particle->pos[1] = floor_y;
        spawn_pos[0] = particle->pos[0];
        spawn_pos[1] = floor_y;
        spawn_pos[2] = particle->pos[2];
        effect_particle_params.param_08 = (s32)floor_y;
        effect_w29_b_spawn_spell(0x26, spawn_pos, particle->rot, 0, 0);

        dust_life = (rand() % 45) + 0x2D;
        effect_particle_params.fade = 0xA;
        effect_particle_extra.param_00 = 6.0f;
        effect_particle_extra.color[0] = 127.0f;
        effect_particle_extra.color[1] = 127.0f;
        effect_particle_extra.color[2] = 127.0f;
        effect_particle_params.life = dust_life;
        effect_particle_params.ctrl = 0;
        effect_particle_params.param_0C = particle->fade_start;

        Vector_Copy(spawn_scale.vec, particle->scale);
        spawn_scale.vec[1] *= 0.5f;
        Vector_Copy(spawn_pos, particle->pos);
        spawn_pos[1] = (f32)((f64)spawn_pos[1] + (((f64)spawn_scale.vec[1] * 32.0) * 0.5));

        spawn_vel[1] = 0.0f;
        spawn_vel[2] = 0.0f;
        spawn_vel[0] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * -0.7853982f) + -0.7853982f;
        spawn_color.vec[0] = 96.0f;
        spawn_color.vec[1] = 96.0f;
        spawn_color.vec[2] = 96.0f;
        effect_spawn_particle(9, 0x1E, spawn_pos, spawn_vel, spawn_scale.vec, spawn_color.vec);
    } else {
        particle->timer = 2;
    }

    if (particle->pos[1] >= (f32)(particle->fade_start - 0x1C2)) {
        for (i = 0; i < 3; i++) {
            if (particle->color[i] > 16.0f) {
                particle->color[i] -= 2.0f;
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] + 0.5f;

            if ((particle->color[i] < particle->color_step[i]) && (next_color < 255.0f)) {
                particle->color[i] = next_color;
            }
        }
    }

    particle->scale[1] += 0.2f;
    particle->scale[0] += 0.05f;
}

void enemy_particle_scale_pulse_update(EnemyBounceParticle *particle) {
    f32 scale_vel_y = particle->vel[1];
    f32 scale_rate_xz = particle->vel[0];

    particle->scale[1] += scale_vel_y;
    particle->scale[0] += scale_rate_xz;
    particle->scale[2] += scale_rate_xz;
    particle->vel[1] = scale_vel_y - particle->vel[2];
}

void enemy_particle_bounce_fade_update(EnemyBounceParticle *particle) {
    enemy_particle_step_bounce_physics(particle);
    enemy_particle_bounce_color_step(particle);
}

void enemy_particle_oriented_bounce_init(EnemyBounceParticle *particle) {
    f32 pitch = particle->rot[0];
    f32 speed = particle->speed;
    s32 pitch_idx = (s32)((pitch * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    s32 yaw_idx = (s32)((particle->rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    f32 horiz_speed = speed * sin_cos_table[pitch_idx + 0x400];

    particle->timer = (u32)particle->duration;
    particle->step_count = 0;
    particle->pitch_idx = pitch_idx;
    particle->yaw_idx = yaw_idx;
    particle->vel[0] = horiz_speed * sin_cos_table[yaw_idx];
    particle->vel[1] = speed * sin_cos_table[pitch_idx];
    particle->sub_state = 0;
    particle->vel[2] = horiz_speed * sin_cos_table[yaw_idx + 0x400];

    if ((particle->sub_flags & 0x100U) == 0U) {
        particle->rot[0] = pitch + 1.5707963705062866f;
    }
    particle->rot[0] = -particle->rot[0];
}

void enemy_particle_oriented_bounce_update(EnemyBounceParticle *particle) {
    enemy_particle_step_bounce_physics(particle);
    enemy_act_a_orient_from_vel(particle);
    enemy_particle_bounce_color_step(particle);
}

void enemy_particle_bounce_color_step(EnemyBounceParticle *particle) {
    u32 timer = particle->timer;
    u32 hold_len = (u32)particle->hold_len;
    s32 i;

    if (hold_len < timer) {
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] + particle->color_step[i];

            particle->color[i] = (next_color < 255.0f) ? next_color : 255.0f;
        }
    } else {
        if (timer == hold_len) {
            f32 inv_timer = 1.0f / (f32)(s32)timer;

            particle->color_step[2] = particle->color[2] * inv_timer;
            particle->color_step[0] = particle->color[0] * inv_timer;
            particle->color_step[1] = particle->color[1] * inv_timer;
            if (((particle->flags & 0x10U) != 0U) && ((particle->model->flags & 1U) == 0U)) {
                particle->flags &= 0xEFU;
            }
        }
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] - particle->color_step[i];

            particle->color[i] = (next_color > 0.0f) ? next_color : 0.0f;
        }
    }
}

void enemy_particle_trig_vel_init(EnemyBounceParticle *particle) {
    f32 horiz_speed;

    particle->rot[2] = 0.0f;
    particle->vel[0] = particle->speed * sinf(particle->rot[1]) * cosf(particle->rot[0]);
    particle->vel[1] = particle->speed * sinf(particle->rot[0]);
    horiz_speed = particle->speed * cosf(particle->rot[1]);
    particle->sub_state = 1;
    particle->timer = (u32)particle->duration;
    particle->vel[2] = horiz_speed * cosf(particle->rot[0]);
}
