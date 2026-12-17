/* Enemy particle spin/tumble scale-fade, cylinder fall, part tracking, and accel-trail callbacks. */
#include "common.h"
#include "enemy/enemy_particle_motion.h"
#include <stdlib.h>

static f32 enemy_particle_motion_wrap_angle(f32 angle) {
    if (angle > PI) {
        return angle - TWO_PI;
    }
    if (angle < -PI) {
        return angle + TWO_PI;
    }
    return angle;
}

static void enemy_particle_motion_init_color_steps(EnemyParticleMotionFx *particle, f32 *color_step, f32 fade_frames) {
    s32 i;

    for (i = 0; i < 3; i++) {
        color_step[i] = (color_step[i] - particle->color[i]) / fade_frames;
    }
}

static void enemy_particle_motion_step_masked_scale(EnemyParticleMotionFx *particle, f32 scale_step) {
    u32 sub_flags = particle->sub.flags;
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((sub_flags & (2U << i)) == 0U) {
            particle->scale[i] += scale_step;
        }
    }
}

static void enemy_particle_motion_step_color_fade(EnemyParticleMotionFx *particle, f32 *color_step, s32 clear_flag_on_hold) {
    u32 timer = particle->timer;
    u32 hold_len = (u32)particle->hold_len;
    s32 i;

    if (hold_len < timer) {
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] + color_step[i];
            particle->color[i] = (next_color < 255.0f) ? next_color : 255.0f;
        }
    } else {
        if (timer == hold_len) {
            f32 inv_timer = 1.0f / (f32)(s32)timer;
            color_step[2] = particle->color[2] * inv_timer;
            color_step[0] = particle->color[0] * inv_timer;
            color_step[1] = particle->color[1] * inv_timer;
            if (clear_flag_on_hold != 0 && (particle->flags & 0x10U) != 0U &&
                (particle->model->flags & 1U) == 0U) {
                particle->flags &= (u8)~0x10U;
            }
        }
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] - color_step[i];
            particle->color[i] = (next_color > 0.0f) ? next_color : 0.0f;
        }
    }
}

static void enemy_particle_motion_init_accel_trail_common(EnemyParticleMotionFx *particle, u8 sub_state, s32 flip_pitch) {
    s32 duration = particle->duration;
    f32 start_scale = particle->scale[0];
    f32 fade_frames = (f32)(duration - particle->hold_len);

    particle->sub_state = sub_state;
    particle->pitch_idx = (s32)((particle->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    particle->yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    if (flip_pitch != 0) {
        particle->rot[0] = -particle->rot[0];
    }
    particle->scale[3] = 1.0f;
    particle->scale[2] = start_scale;
    particle->timer = (u32)duration;
    particle->work.accel_trail.scale_step = (particle->scale[1] - start_scale) / (f32)duration;
    particle->scale[1] = start_scale;
    enemy_particle_motion_init_color_steps(particle, particle->work.accel_trail.color_step, fade_frames);
}

void enemy_particle_spin_scale_fade_update(EnemyParticleMotionFx *particle) {
    if ((particle->sub.flags & 0x10U) != 0U) {
        effect_fx_snap_behind_player(particle);
    }
    enemy_particle_motion_step_masked_scale(particle, particle->work.spin_fade.scale_step);
    particle->rot[2] = enemy_particle_motion_wrap_angle(particle->rot[2] + particle->work.spin_fade.z_rot_speed);
    enemy_particle_motion_step_color_fade(particle, particle->work.spin_fade.color_step, 0);
}

void enemy_particle_part_track_init(EnemyParticleMotionFx *particle) {
    EnemyParticleMotionModel *model = particle->model;
    u16 part_count = model->part_count;
    s32 zero_count = 0;
    s32 reset_parts = 1;
    s32 found_part = 0x270F;
    s32 i;

    particle->sub_state = 0;
    particle->timer = (u32)particle->duration;

    for (i = 0; i < (s32)part_count; i++) {
        u8 part_state = model->parts[i].part_state;

        if (part_state >= part_count) {
            reset_parts = 0;
            break;
        }
        if (part_state == 0) {
            zero_count++;
            if (zero_count >= 2) {
                break;
            }
        }
    }

    if (reset_parts != 0 && zero_count >= 2) {
        for (i = 0; i < (s32)part_count; i++) {
            model->parts[i].part_state = (u8)i;
        }
    }

    for (i = 0; i < (s32)part_count; i++) {
        if (model->parts[i].part_state == 1) {
            found_part = i;
            break;
        }
    }

    found_part &= 0xFFFF;
    particle->active_part_idx = found_part;
    if (found_part == 0x270F) {
        particle->active_id = 0;
        return;
    }
    particle->rot[0] = -particle->rot[0];
}

void enemy_particle_spin_scale_fade_init(EnemyParticleMotionFx *particle) {
    s32 duration = particle->duration;
    f32 start_scale = particle->scale[0];
    f32 fade_frames = (f32)(duration - particle->hold_len);

    particle->scale[2] = start_scale;
    particle->color[3] = 128.0f;
    particle->sub_state = 0;
    particle->work.spin_fade.scale_step = (particle->scale[1] - start_scale) / (f32)duration;
    particle->timer = (u32)duration;
    particle->scale[1] = start_scale;
    particle->rot[0] = -particle->rot[0];
    enemy_particle_motion_init_color_steps(particle, particle->work.spin_fade.color_step, fade_frames);
}

void enemy_particle_tumble_scale_fade_update(EnemyParticleMotionFx *particle) {
    s32 i;

    if ((particle->sub.flags & 0x10U) != 0U) {
        effect_fx_snap_behind_player(particle);
    }
    enemy_particle_motion_step_masked_scale(particle, particle->work.spin_fade.scale_step);
    for (i = 0; i < 3; i++) {
        particle->rot[i] = enemy_particle_motion_wrap_angle(particle->rot[i] + particle->work.spin_fade.rot_speed[i]);
    }
    enemy_particle_motion_step_color_fade(particle, particle->work.spin_fade.color_step, 0);
}

void enemy_particle_cylinder_fall_update(EnemyParticleMotionFx *particle) {
    f32 yaw_angle = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) - PI;
    f32 radial_offset = particle->work.cylinder_fall.spread_radius * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f));
    s32 yaw_idx = (s32)((yaw_angle * 4096.0f) / TWO_PI) & 0xFFF;
    f32 fall_speed = particle->work.cylinder_fall.fall_speed + particle->work.cylinder_fall.gravity;
    f32 shrink_step;
    f32 next_scale[3];
    s32 i;

    particle->pos[0] = particle->work.cylinder_fall.origin_x - (radial_offset * sin_cos_table[yaw_idx]);
    particle->pos[1] -= fall_speed;
    particle->work.cylinder_fall.fall_speed = fall_speed;
    particle->pos[2] = particle->work.cylinder_fall.origin_z - (radial_offset * sin_cos_table[yaw_idx + 0x400]);

    if (particle->sub.bytes.mode != 0) {
        particle->rot[2] = PI - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI);
    }

    if (particle->pos[1] < (f32)particle->min_height) {
        particle->timer = 1;
        return;
    }

    shrink_step = particle->work.cylinder_fall.shrink_step;
    for (i = 0; i < 3; i++) {
        next_scale[i] = particle->scale[i] - shrink_step;
        if (next_scale[i] < 0.0f) {
            particle->timer = 1;
            return;
        }
    }

    for (i = 0; i < 3; i++) {
        particle->scale[i] = next_scale[i];
    }
    particle->timer = 2;
}

void enemy_particle_accel_trail_init(EnemyParticleMotionFx *particle) {
    enemy_particle_motion_init_accel_trail_common(particle, 1, 0);
}

void enemy_particle_accel_trail_update(EnemyParticleMotionFx *particle) {
    s32 pitch_idx = particle->pitch_idx;
    s32 yaw_idx = particle->yaw_idx;
    f32 speed = particle->work.accel_trail.speed;
    f32 horiz_speed = speed * sin_cos_table[pitch_idx + 0x400];

    particle->pos[0] -= horiz_speed * sin_cos_table[yaw_idx];
    particle->pos[1] -= speed * sin_cos_table[pitch_idx];
    particle->pos[2] -= horiz_speed * sin_cos_table[yaw_idx + 0x400];
    particle->work.accel_trail.speed += particle->work.accel_trail.accel;
    particle->rot[2] = enemy_particle_motion_wrap_angle(particle->rot[2] + particle->work.accel_trail.z_rot_speed);
    enemy_particle_motion_step_masked_scale(particle, particle->work.accel_trail.scale_step);
    enemy_particle_motion_step_color_fade(particle, particle->work.accel_trail.color_step, 1);
}

void enemy_particle_accel_trail_flipped_init(EnemyParticleMotionFx *particle) {
    enemy_particle_motion_init_accel_trail_common(particle, 0, 1);
}
