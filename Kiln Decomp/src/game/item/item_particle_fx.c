/* Particle physics, aiming, model part state validation, and spark emitters. */
#include "common.h"
#include "item/item_particle_fx.h"
#include <math.h>
#include <stdlib.h>

static void item_particle_apply_gravity_pos(ItemFxParticle *particle) {
    f32 next_vel_y = particle->vel[1] - 0.294f;

    particle->pos[0] -= particle->vel[0];
    particle->pos[1] -= next_vel_y;
    particle->pos[2] -= particle->vel[2];
    particle->vel[1] = next_vel_y;
}

static void item_particle_apply_bounce(ItemFxParticle *particle, f32 prev_vel_y) {
    f32 floor_y = (f32)particle->fade_start;
    f32 next_vel_y = prev_vel_y - 0.294f;
    f32 next_y = particle->pos[1] - prev_vel_y;
    f32 vel_x = particle->vel[0];
    f32 vel_z = particle->vel[2];

    particle->pos[1] = next_y;
    particle->pos[0] -= vel_x;
    particle->pos[2] -= vel_z;
    particle->vel[1] = next_vel_y;

    if (next_y > floor_y) {
        particle->pos[1] = floor_y;
        particle->vel[2] = vel_z * 0.5f;
        particle->vel[1] = next_vel_y * -0.25f;
        particle->vel[0] = vel_x * 0.5f;
    }
}

static void item_particle_fade_color_down(ItemFxParticle *particle) {
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 next_color = particle->color[i] - particle->color_step[i];

        particle->color[i] = (next_color > 0.0f) ? next_color : 0.0f;
    }
}

static void item_particle_init_fade_steps(ItemFxParticle *particle, u32 timer) {
    f32 inv_timer = 1.0f / (f32)(s32)timer;

    particle->color_step[2] = particle->color[2] * inv_timer;
    particle->color_step[0] = particle->color[0] * inv_timer;
    particle->color_step[1] = particle->color[1] * inv_timer;
}

void item_particle_vel_fade_update(ItemFxParticle *particle) {
    u32 timer = particle->timer;
    u32 hold_len = (u32)particle->hold_len;
    s32 i;

    item_particle_apply_gravity_pos(particle);

    if (hold_len < timer) {
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] + particle->color_step[i];

            particle->color[i] = (next_color < 255.0f) ? next_color : 255.0f;
        }
    } else {
        if (timer == hold_len) {
            item_particle_init_fade_steps(particle, timer);
        }
        item_particle_fade_color_down(particle);
    }
}

void item_calc_aim_angles(f32 *src_pos, f32 *target_pos, f32 *out_pitch, f32 *out_yaw) {
    f32 delta_x = target_pos[0] - src_pos[0];
    f32 delta_y = target_pos[1] - src_pos[1];
    f32 delta_z = target_pos[2] - src_pos[2];
    f32 horiz_dist;

    *out_yaw = atan2f(-delta_x, -delta_z);
    horiz_dist = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    *out_pitch = atan2f(-delta_y, horiz_dist);
}

void item_reset_invalid_part_states(ItemFxPartModel *model) {
    u16 part_count = model->part_count;
    s32 invalid_count = 0;
    s32 i;

    for (i = 0; i < (s32)part_count; i++) {
        u8 part_state = model->parts[i].part_state;

        if (part_state != 0) {
            if (part_state >= model->part_count) {
                return;
            }
        } else {
            if (invalid_count >= 2) {
                break;
            }
            invalid_count += 1;
        }
    }

    if (invalid_count < 2) {
        return;
    }

    for (i = 0; i < (s32)model->part_count; i++) {
        model->parts[i].part_state = (u8)i;
    }
}

void item_particle_scatter_burst_spawn(ItemFxParticle *particle) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    ItemFxVec4 spawn_scale = mapobj_unit_vec4;
    ItemFxVec4 spawn_color = enemy_particle_default_color;
    s32 i;

    particle->rot[0] = -particle->rot[0];

    for (i = 1; i < 5; i++) {
        f32 step_index = (f32)i;
        s32 pitch_idx = particle->pitch_idx;
        s32 yaw_idx = particle->yaw_idx;
        f32 step_dist = step_index * particle->scale[2] * 24.0f;
        f32 horiz_dist = step_dist * sin_cos_table[pitch_idx + 0x400];
        f32 trail_scale;

        spawn_pos[0] = particle->pos[0] - (horiz_dist * sin_cos_table[yaw_idx]);
        spawn_pos[1] = (particle->pos[1] - (step_dist * sin_cos_table[pitch_idx])) - 16.0f;
        spawn_pos[2] = particle->pos[2] - (horiz_dist * sin_cos_table[yaw_idx + 0x400]);

        effect_particle_params.life = particle->duration;
        effect_particle_params.fade = particle->hold_len;
        effect_particle_params.param_08 = 0;
        effect_particle_params.param_0C = particle->fade_start;
        effect_particle_params.ctrl = 0;

        effect_particle_extra.param_00 =
            (step_index * 1.8f) + (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 4.0f);

        trail_scale = (f32)(((f64)particle->scale[2] * 0.25) * (f64)(5 - i));
        spawn_scale.vec[0] = trail_scale;
        spawn_scale.vec[1] = trail_scale;
        spawn_scale.vec[2] = trail_scale;

        effect_particle_extra.param_10 = trail_scale / (f32)effect_particle_params.life;
        effect_particle_extra.color[0] = particle->color_step[0];
        effect_particle_extra.color[1] = particle->color_step[1];
        effect_particle_extra.color[2] = particle->color_step[2];

        Vector_Copy(spawn_color.vec, particle->color);
        Vector_Copy(spawn_vel, particle->rot);

        spawn_vel[0] +=
            0.19634954631328583f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.3926991f);
        spawn_vel[1] +=
            0.5235988f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.0471975803375244f);

        effect_spawn_particle(0x12, 0x21, spawn_pos, spawn_vel, spawn_scale.vec, spawn_color.vec);
    }

    particle->timer = 1;
}

void item_particle_bounce_fade_step(ItemFxParticle *particle) {
    u32 timer = particle->timer;
    u32 hold_len = (u32)particle->hold_len;
    s32 i;

    particle->rot[0] *= 0.98f;
    item_particle_apply_bounce(particle, particle->vel[1]);

    if (hold_len < timer) {
        for (i = 0; i < 3; i++) {
            f32 next_color = particle->color[i] + particle->color_step[i];

            if (next_color < 255.0f) {
                particle->color[i] = next_color;
            }
        }
    } else {
        if (timer == hold_len) {
            item_particle_init_fade_steps(particle, timer);
        }
        item_particle_fade_color_down(particle);
    }
}

void item_spawn_dist_spark(f32 *pos_a, f32 *pos_b) {
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    ItemFxVec4 spawn_scale = mapobj_unit_vec4;
    ItemFxVec4 spawn_color = enemy_particle_default_color;
    f32 dist = Vec_Distance3D(pos_a, pos_b);

    effect_particle_extra.param_00 = dist;
    if (dist >= 30.0f) {
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.param_10 = 1;
        effect_particle_params.param_14 = 0x64;
        effect_particle_params.param_18 = 0;

        effect_particle_extra.param_04 = pos_b[0];
        effect_particle_extra.param_08 = pos_b[1];
        effect_particle_extra.param_0C = pos_b[2];

        spawn_scale.vec[0] = 0.5f;
        spawn_scale.vec[1] = 0.5f;
        spawn_scale.vec[2] = 0.25f;

        spawn_color.vec[0] = 96.0f;
        spawn_color.vec[1] = 96.0f;
        spawn_color.vec[2] = 192.0f;

        effect_spawn_particle(0xB, 0x2B, pos_a, spawn_vel, spawn_scale.vec, spawn_color.vec);
    }
}

void item_particle_step_pos(ItemFxParticle *particle) {
    particle->pos[0] -= particle->vel[0];
    particle->pos[1] -= particle->vel[1];
    particle->pos[2] -= particle->vel[2];
}

void item_particle_bounce_decay_update(ItemFxParticle *particle) {
    particle->flags &= 0xEF;
    particle->rot[0] *= 0.95f;
    item_particle_apply_bounce(particle, particle->vel[1]);
    item_particle_fade_color_down(particle);
}
