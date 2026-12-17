/* Enemy flare beam, camera orbit, velocity fade, and chain burst particle callbacks. */
#include "common.h"
#include "enemy/enemy_particle_trail.h"
#include <math.h>
#include <stdlib.h>

static f32 enemy_particle_trail_wrap_angle(f32 angle) {
    if (angle > PI) {
        return angle - TWO_PI;
    }
    if (angle < -PI) {
        return angle + TWO_PI;
    }
    return angle;
}

static void enemy_particle_trail_init_color_steps(EnemyTrailParticle *particle, f32 *color_step, f32 fade_frames) {
    s32 i;

    for (i = 0; i < 3; i++) {
        color_step[i] = (color_step[i] - particle->color[i]) / fade_frames;
    }
}

void enemy_particle_flare_beam_init(EnemyTrailParticle *particle) {
    s32 duration = particle->duration;
    f32 start_scale = particle->scale[0];
    f32 fade_frames = (f32)(duration - particle->hold_len);
    f32 neg_pitch = -particle->rot[0];

    enemy_particle_trail_init_color_steps(particle, particle->work.flare_beam.color_step, fade_frames);
    particle->work.flare_beam.cur_scale = start_scale;
    particle->color[0] = 64.0f;
    particle->color[3] = 128.0f;
    particle->sub_state = 0;
    particle->timer = (u32)duration;
    particle->work.flare_beam.saved_pitch = neg_pitch;
    particle->work.flare_beam.scale_step = (particle->scale[1] - start_scale) / (f32)duration;
    particle->rot[0] = neg_pitch;
    particle->color[2] = 64.0f;
    particle->color[1] = 64.0f;
}

void enemy_particle_flare_beam_update(EnemyTrailParticle *particle) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EnemyTrailVec4 spawn_scale;
    EnemyTrailVec4 spawn_color;
    f32 cur_scale;
    u32 timer;
    u32 hold_len;
    s32 i;

    cur_scale = particle->work.flare_beam.cur_scale + particle->work.flare_beam.scale_step;
    timer = particle->timer;
    hold_len = (u32)particle->hold_len;
    spawn_scale = mapobj_unit_vec4;
    spawn_color = enemy_particle_default_color;

    particle->scale[0] = cur_scale;
    particle->work.flare_beam.cur_scale = cur_scale;
    particle->scale[2] = cur_scale;
    particle->scale[1] = cur_scale;

    if (hold_len < timer) {
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] + particle->work.flare_beam.color_step[i];
            particle->color[i] = (next_color < 255.0f) ? next_color : 255.0f;
        }
    } else {
        if (timer == hold_len) {
            f32 inv_timer = 1.0f / (f32)(s32)timer;
            particle->work.flare_beam.color_step[2] = particle->color[2] * inv_timer;
            particle->work.flare_beam.color_step[0] = particle->color[0] * inv_timer;
            particle->work.flare_beam.color_step[1] = particle->color[1] * inv_timer;
        }
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] - particle->work.flare_beam.color_step[i];
            particle->color[i] = (next_color > 0.0f) ? next_color : 0.0f;
        }
    }

    Vector_Copy(particle->rot, game_camera_rot);
    particle->pitch_idx = (s32)((particle->work.flare_beam.saved_pitch * 4096.0f) / TWO_PI) & 0xFFF;
    particle->yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    particle->rot[0] = -particle->rot[0];

    for (i = 0; i < 8; i++) {
        f32 frac = (f32)i * 0.125f;
        s32 pitch_idx = particle->pitch_idx;
        s32 yaw_idx = particle->yaw_idx;
        f32 step_dist = particle->work.flare_beam.cur_scale * 16.0f * frac;
        f32 horiz_dist = step_dist * sin_cos_table[pitch_idx + 0x400];
        f32 ring_scale = particle->work.flare_beam.cur_scale * sqrtf(1.0f - (frac * frac));

        effect_particle_params.fade = 0;
        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;

        Vector_Copy(spawn_pos, particle->pos);
        Vector_Copy(spawn_vel, particle->rot);
        Vector_Copy(spawn_color.vec, particle->color);

        spawn_pos[0] += horiz_dist * sin_cos_table[yaw_idx];
        spawn_pos[1] += step_dist * sin_cos_table[pitch_idx];
        spawn_pos[2] += horiz_dist * sin_cos_table[yaw_idx + 0x400];

        spawn_scale.vec[0] = ring_scale;
        spawn_scale.vec[1] = ring_scale;
        spawn_scale.vec[2] = ring_scale;

        effect_spawn_particle(particle->variant, 0xA, spawn_pos, spawn_vel, spawn_scale.vec, spawn_color.vec);
    }
}

void enemy_particle_camera_orbit_update(EnemyTrailParticle *particle) {
    f32 angular_vel = particle->work.camera_orbit.angular_vel + particle->work.camera_orbit.angular_accel;
    f32 angle = enemy_particle_trail_wrap_angle(particle->work.camera_orbit.angle + angular_vel);
    s32 angle_idx = (s32)((angle * 4096.0f) / TWO_PI) & 0xFFF;
    f32 radius = particle->work.camera_orbit.radius;

    particle->work.camera_orbit.angular_vel = angular_vel;
    particle->work.camera_orbit.angle = angle;
    particle->pos[0] = game_camera[0] - (radius * sin_cos_table[angle_idx]);
    particle->pos[2] = game_camera[2] - (radius * sin_cos_table[angle_idx + 0x400]);
}

void enemy_particle_vel_fade_init(EnemyTrailParticle *particle) {
    s32 pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    s32 yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    f32 speed = particle->work.vel_fade.speed;
    f32 fade_frames = (f32)(particle->duration - particle->hold_len);
    f32 horiz_speed = speed * sin_cos_table[pitch_idx + 0x400];

    particle->timer = (u32)(particle->duration + particle->variant);
    particle->step_count = 0;
    particle->fade_start = (s32)particle->pos[1];
    particle->pitch_idx = pitch_idx;
    particle->yaw_idx = yaw_idx;
    particle->work.vel_fade.vel[0] = horiz_speed * sin_cos_table[yaw_idx];
    particle->work.vel_fade.vel[1] = speed * sin_cos_table[pitch_idx];
    particle->work.vel_fade.vel[2] = horiz_speed * sin_cos_table[yaw_idx + 0x400];
    particle->rot[0] = -particle->rot[0];
    enemy_particle_trail_init_color_steps(particle, particle->work.vel_fade.color_step, fade_frames);
    particle->sub_state = 0;
}

void enemy_particle_chain_burst_init(EnemyTrailParticle *particle) {
    f32 start_pitch = particle->rot[0];

    particle->sub_state = 0;
    particle->timer = (u32)effect_particle_params.fade;
    particle->rot[0] = -start_pitch;
    particle->work.chain_burst.max_cone = TWO_PI - particle->work.chain_burst.min_cone;
    particle->work.chain_burst.base_pitch = start_pitch;
}

void enemy_particle_chain_burst_update(EnemyTrailParticle *particle) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EnemyTrailVec4 spawn_scale;
    EnemyTrailVec4 spawn_color;
    s32 attempt;

    spawn_scale = mapobj_unit_vec4;
    spawn_color = enemy_particle_bright_color;

    if ((particle->variant > 0) && (particle->timer == 1U)) {
        for (attempt = 0; attempt < 2; attempt++) {
            s32 pitch_idx;
            s32 yaw_idx;
            f32 step_dist;
            f32 horiz_dist;

            enemy_particle_sample_burst_angles(particle, spawn_vel);
            Vector_Copy(spawn_pos, particle->pos);
            Vector_Copy(spawn_scale.vec, particle->scale);
            Vector_Copy(spawn_color.vec, particle->color);

            pitch_idx = (s32)((particle->work.chain_burst.base_pitch * 4096.0f) / TWO_PI) & 0xFFF;
            yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
            step_dist = particle->work.chain_burst.step_dist * particle->scale[2];
            horiz_dist = step_dist * sin_cos_table[pitch_idx + 0x400];

            particle->pitch_idx = pitch_idx;
            particle->yaw_idx = yaw_idx;
            spawn_pos[0] -= horiz_dist * sin_cos_table[yaw_idx];
            spawn_pos[1] -= step_dist * sin_cos_table[pitch_idx];
            spawn_pos[2] -= horiz_dist * sin_cos_table[yaw_idx + 0x400];

            item_w44_c_copy_block64(&particle->duration, &effect_particle_params);
            effect_particle_params.param_08 -= 1;
            effect_spawn_particle(0xB, 0x1C, spawn_pos, spawn_vel, spawn_scale.vec, spawn_color.vec);

            particle->variant = 0;
            particle->timer = 0x1EU;
            if (particle->duration < (rand() % 100)) {
                break;
            }
        }
    } else if ((particle->variant == 0) && (particle->timer < 0x1EU)) {
        u32 timer = particle->timer;
        f32 fade_ratio = (f32)(timer - 1U) / (f32)timer;

        particle->color[0] *= fade_ratio;
        particle->color[2] *= fade_ratio;
        particle->color[1] *= fade_ratio;
    }
}

void enemy_particle_sample_burst_angles(EnemyTrailParticle *particle, f32 *out_angles) {
    f32 jitter_range = particle->work.chain_burst.jitter_range;
    f32 pitch = particle->work.chain_burst.base_pitch +
                ((jitter_range * 0.5f) - (jitter_range * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    f32 yaw;
    f32 diff;

    pitch = enemy_particle_trail_wrap_angle(pitch);
    out_angles[0] = pitch;
    diff = fabsf(pitch - particle->work.chain_burst.ref_pitch);
    if ((particle->work.chain_burst.min_cone < diff) && (diff < particle->work.chain_burst.max_cone)) {
        out_angles[0] = (out_angles[0] + particle->work.chain_burst.ref_pitch) * 0.5f;
    }

    jitter_range = particle->work.chain_burst.jitter_range;
    yaw = particle->rot[1] +
          ((jitter_range * 0.5f) - (jitter_range * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    yaw = enemy_particle_trail_wrap_angle(yaw);
    out_angles[1] = yaw;
    diff = fabsf(yaw - particle->work.chain_burst.ref_yaw);
    if ((particle->work.chain_burst.min_cone < diff) && (diff < particle->work.chain_burst.max_cone)) {
        out_angles[1] = (out_angles[1] + particle->work.chain_burst.ref_yaw) * 0.5f;
    }
}

void enemy_particle_planar_vel_init(EnemyTrailParticle *particle) {
    s32 pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    s32 yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    f32 horiz_speed = particle->work.vel_fade.speed * sin_cos_table[pitch_idx + 0x400];

    particle->step_count = 0;
    particle->pitch_idx = pitch_idx;
    particle->yaw_idx = yaw_idx;
    particle->work.vel_fade.vel[0] = horiz_speed * sin_cos_table[yaw_idx];
    particle->work.vel_fade.vel[1] = 0.0f;
    particle->work.vel_fade.vel[2] = horiz_speed * sin_cos_table[yaw_idx + 0x400];
    particle->sub_state = 1;
}
