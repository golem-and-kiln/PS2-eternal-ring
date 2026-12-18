/* Enemy particle fade, ring-pulse, trail-snap, spherical motion, part-tracking, and spin callbacks. */
#include "common.h"
#include "enemy/enemy_particle_fade.h"
#include <math.h>

static f32 enemy_particle_wrap_angle(f32 angle) {
    if (angle > PI) {
        return angle - TWO_PI;
    }
    if (angle < -PI) {
        return angle + TWO_PI;
    }
    return angle;
}

static void enemy_particle_init_color_steps(EnemyFxParticle *particle, f32 fade_frames) {
    particle->color_step[0] = (particle->color_step[0] - particle->color[0]) / fade_frames;
    particle->color_step[1] = (particle->color_step[1] - particle->color[1]) / fade_frames;
    particle->color_step[2] = (particle->color_step[2] - particle->color[2]) / fade_frames;
}

static void enemy_particle_step_color_fade(EnemyFxParticle *particle) {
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
        }
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] - particle->color_step[i];
            particle->color[i] = (next_color > 0.0f) ? next_color : 0.0f;
        }
    }
}

void enemy_particle_fade_init(EnemyFxParticle *particle) {
    s32 duration = particle->duration;
    f32 fade_frames = (f32)(duration - particle->hold_len);

    particle->sub_state = 0;
    particle->timer = (u32)duration;
    enemy_particle_init_color_steps(particle, fade_frames);
}

void enemy_particle_ring_pulse_update(EnemyFxParticle *particle) {
    s32 duration;
    u32 timer;

    particle->rot[1] = enemy_particle_wrap_angle(particle->rot[1] + particle->vel[1]);
    duration = particle->duration;
    timer = particle->timer;
    if (particle->sub.bytes.mode == 0) {
        f32 progress = (f32)((u32)duration - timer) / (f32)duration;
        particle->scale[0] = particle->speed * progress;
        particle->scale[2] = particle->speed * progress;
    }
    particle->scale[1] = particle->vel[0] * sinf(((f32)timer * PI) / (f32)duration);
    enemy_particle_step_color_fade(particle);
}

void enemy_particle_trail_snap_update(EnemyFxParticle *particle) {
    f32 step_dist;

    if ((particle->sub.flags & 0x10U) != 0U) {
        step_dist = particle->speed * (f32)((u32)particle->duration - particle->timer);
        effect_fx_snap_behind_player(particle);
    } else {
        step_dist = particle->speed;
    }

    particle->pos[0] -= step_dist * particle->vel[1];
    particle->pos[1] -= step_dist * particle->vel[2];
    particle->pos[2] -= step_dist * particle->drag;
    particle->speed += particle->vel[0];
    enemy_particle_step_color_fade(particle);
}

void enemy_particle_spherical_fade_init(EnemyFxParticle *particle) {
    s32 duration = particle->duration;
    f32 fade_frames = (f32)(duration - particle->hold_len);

    particle->timer = (u32)duration;
    particle->sub_state = 0;
    particle->pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    particle->yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    particle->rot[0] = -particle->rot[0];
    enemy_particle_init_color_steps(particle, fade_frames);
}

void enemy_particle_spherical_fade_update(EnemyFxParticle *particle) {
    s32 pitch_idx = particle->pitch_idx;
    s32 yaw_idx = particle->yaw_idx;
    f32 speed = particle->speed;
    f32 horiz_speed = speed * sin_cos_table[pitch_idx + 0x400];

    particle->pos[0] -= horiz_speed * sin_cos_table[yaw_idx];
    particle->pos[1] -= speed * sin_cos_table[pitch_idx];
    particle->pos[2] -= horiz_speed * sin_cos_table[yaw_idx + 0x400];
    enemy_particle_step_color_fade(particle);
}

void enemy_particle_part_track_update(EnemyFxParticle *particle) {
    u8 interval = particle->sub.bytes.mode;
    s32 part_idx;

    if (particle->hold_len != 0) {
        particle->timer = 2;
    }
    if (interval != 0 && (game_frame_counter % interval) != 0U) {
        return;
    }

    part_idx = item_w44_c_find_active_part(particle->model);
    if (part_idx == 0x270F) {
        particle->timer = 1;
        return;
    }

    if (particle->variant == part_idx) {
        EnemyFxModel *model = particle->model;
        s32 i;

        for (i = 0; i < (s32)model->part_count; i++) {
            s32 part_count = (s32)model->part_count;
            model->parts[i].part_state = (u8)(((part_count - part_idx) + i) % part_count);
        }
    }
    particle->variant = part_idx;
}

void enemy_particle_spin_update(EnemyFxParticle *particle) {
    particle->speed += particle->vel[0];
    if (particle->scale[1] < 64.0f) {
        particle->scale[1] += particle->speed;
    }
    particle->rot[2] = enemy_particle_wrap_angle(particle->rot[2] + particle->drag);
    enemy_particle_step_color_fade(particle);
}

void enemy_particle_scale_fade_init(EnemyFxParticle *particle) {
    s32 duration = particle->duration;
    f32 start_scale = particle->scale[0];
    f32 fade_frames = (f32)(duration - particle->hold_len);

    particle->sub_state = 1;
    particle->scale[2] = start_scale;
    particle->color[3] = 128.0f;
    particle->timer = (u32)duration;
    particle->speed = (particle->scale[1] - start_scale) / (f32)duration;
    particle->scale[1] = start_scale;
    enemy_particle_init_color_steps(particle, fade_frames);
}
