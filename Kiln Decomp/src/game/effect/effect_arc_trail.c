/* Wind-drift particle fade, branching arc trail steering/emission, and pulse burst updates. */
#include "common.h"
#include "effect/effect_arc_trail.h"
#include "math/vec_math.h"
#include "math/vu0.h"
#include <math.h>
#include <stdlib.h>

static f32 effect_wrap_angle(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle -= -6.2831854820251465f;
    }
    return angle;
}

void effect_wind_drift_fade_update(EffectArcTrail *effect) {
    f32 remaining;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    f32 next_scale;
    s32 i;

    remaining = (f32)effect->timer;
    for (i = 0; i < 3; i++) {
        effect->color[i] -= effect->color[i] / remaining;
    }

    if (effect->color[3] < effect->color_step[0]) {
        effect->color[3] += 4.0f;
    }

    vel_x = (effect->vel[0] * 0.99f) - mapobj_effect_drift_wind_vel[0];
    vel_y = effect->vel[1] + 0.016f;
    vel_z = (effect->vel[2] * 0.99f) - mapobj_effect_drift_wind_vel[2];

    effect->vel[0] = vel_x;
    effect->vel[1] = vel_y;
    effect->vel[2] = vel_z;

    effect->pos[0] -= vel_x;
    effect->pos[1] -= vel_y;
    effect->pos[2] -= vel_z;

    next_scale = effect->scale[0] + effect->drag;
    effect->scale[2] = next_scale;
    effect->scale[0] = next_scale;
    effect->scale[1] = next_scale;
}

void effect_arc_branch_init(EffectArcTrail *effect) {
    f32 pitch;

    pitch = effect->rot[0];
    effect->active = 0;
    effect->hold_len += 1;
    effect->timer = (u32)(effect->duration + 0x1E);
    effect->rot[0] = -pitch;
    effect->drag = pitch;
    effect->variant %= 3;
}

void effect_arc_branch_update(EffectArcTrail *effect) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 spawn_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 spawn_scale[4];
    EffectArcTrailVec4 base_color;
    s32 is_branch;
    u32 timer;
    f32 intensity;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 radius;
    f32 horiz;
    s32 effect_id;

    is_branch = 0;

    if ((effect->sub.bytes.mode & 0xF) != 0) {
        effect_arc_spark_emit(effect);
    }

    timer = effect->timer;
    if ((s32)(timer - 0x1E) != effect->step_count) {
        if (timer < 0x1FU) {
            if (timer >= 0x1CU) {
                intensity = 0.0f;
            } else {
                intensity = ((f32)timer / 27.0f) * 0.5f;
            }
            menu_spell_get_palette_color(effect->color, effect->sub.bytes.mode >> 4, intensity);
        }
        return;
    }

    while (1) {
        Vector_Copy(spawn_rot, effect->rot);
        spawn_rot[0] = effect->drag;
        pitch_idx = (s32)((spawn_rot[0] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        yaw_idx = (s32)((spawn_rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        Vector_Copy(spawn_pos, effect->pos);

        radius = effect->scale[2] * 50.0f;
        horiz = radius * sin_cos_table[pitch_idx + 0x400];
        spawn_pos[0] -= horiz * sin_cos_table[yaw_idx];
        spawn_pos[2] -= horiz * sin_cos_table[yaw_idx + 0x400];
        spawn_pos[1] -= radius * sin_cos_table[pitch_idx];

        if (effect_arc_steer_toward(effect, spawn_pos, spawn_rot) != 0) {
            return;
        }

        spawn_scale[0] = 0.0f;
        spawn_scale[1] = 0.0f;
        spawn_scale[2] = 0.0f;
        spawn_scale[3] = 1.0f;
        base_color = effect_arc_trail_default_color;
        (void)base_color;

        item_w44_c_copy_block64(&effect->duration, &effect_particle_params);
        effect_id = mapobj_burst_effect_ids[effect->variant][rand() % 4];
        Vector_Copy(spawn_scale, effect->scale);

        if (is_branch != 0) {
            effect_arc_offset_branch_pos(effect, &effect_particle_extra);
            spawn_scale[0] *= 0.5f;
            spawn_scale[1] *= 0.5f;
            if (spawn_scale[2] > 0.25f) {
                spawn_scale[2] *= 0.75f;
            }
            effect_particle_params.param_14 = (effect_particle_params.param_14 + 0x64) / 2;
        }

        effect_spawn_particle(effect_id, 0x32, spawn_pos, spawn_rot, spawn_scale, effect->color);
        if (is_branch != 0) {
            break;
        }
        if (((f32)effect->step_inc / 100.0f) >= ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))) {
            break;
        }
        is_branch = 1;
    }

    effect->sub.bytes.mode &= 0xF0;
}

void effect_arc_spark_emit(EffectArcTrail *effect) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    EffectArcTrailVec4 spawn_scale;
    f32 spawn_color[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 spread;
    f32 half_spread;

    spawn_scale = effect_arc_trail_default_scale;

    spread = effect->scale[2] * 64.0f;
    if ((effect->hold_len & 3) != 0) {
        return;
    }

    effect_particle_params.life = 0xC;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 8;
    effect_particle_extra.param_10 = 1.0471975803375244f;
    menu_spell_get_palette_color(effect_particle_extra.color, effect->sub.bytes.mode >> 4, 1.5f);
    menu_spell_get_palette_color(spawn_color, effect->sub.bytes.mode >> 4, 1.0f);

    spawn_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.75f) + 0.75f) * effect->scale[2];
    Vector_Copy(spawn_pos, effect->pos);

    half_spread = spread * 0.5f;
    spawn_pos[0] += half_spread - (spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)));
    spawn_pos[1] += half_spread - (spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)));
    spawn_pos[2] += half_spread - (spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)));

    effect_spawn_particle(0x22, 0x10, spawn_pos, effect->rot, spawn_scale.vec, spawn_color);
}

s32 effect_arc_steer_toward(EffectArcTrail *effect, f32 *target_pos, f32 *rot) {
    f32 step_vel[4];
    f32 dist;
    f32 jitter;
    f32 angle_x;
    f32 angle_y;

    step_vel[0] = effect->vel[0];
    step_vel[1] = effect->vel[1];
    step_vel[2] = effect->vel[2];
    step_vel[3] = 1.0f;

    effect_aim_rot_toward(target_pos, rot, step_vel, 3.1415927410125732f);
    dist = Vec_Distance3D(step_vel, target_pos);
    if (effect->speed <= 0.0f) {
        jitter = 0.0f;
    } else {
        jitter = (dist * 1.5707963705062866f) / effect->speed;
    }

    if ((dist < (effect->scale[2] * 50.0f)) || ((effect->base_x < effect->hold_len) && (effect->base_x != 0))) {
        effect->sub.bytes.mode &= 0xF0;
        return 1;
    }

    angle_x = rot[0] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[0] = angle_x;
    rot[0] = effect_wrap_angle(angle_x);

    angle_y = rot[1] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[1] = angle_y;
    rot[1] = effect_wrap_angle(angle_y);

    return 0;
}

void effect_arc_offset_branch_pos(EffectArcTrail *effect, EffectArcTrailParticleExtra *extra) {
    f32 delta[4];
    f32 branch_dist;
    f32 pitch_angle;
    f32 yaw_angle;
    f32 horiz;

    delta[0] = extra->pos[0];
    delta[1] = extra->pos[1];
    delta[2] = extra->pos[2];
    delta[3] = 1.0f;

    branch_dist = (f32)((f64)Vec_Distance3D(delta, effect->pos) * 0.75);
    Vector_Subtract(delta, delta, effect->pos);
    pitch_angle = atan2f(-delta[0], -delta[2]);

    do {
        pitch_angle += 0.5235988f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 1.0471975803375244f);
        pitch_angle = effect_wrap_angle(pitch_angle);
    } while ((pitch_angle > -0.7853982f) || (pitch_angle < -2.356194496154785f));

    yaw_angle = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f) + -3.1415927410125732f;
    horiz = branch_dist * cosf(pitch_angle);
    extra->pos[0] = effect->pos[0] - (horiz * sinf(yaw_angle));
    extra->pos[1] = effect->pos[1] - (branch_dist * sinf(pitch_angle));
    extra->pos[2] = effect->pos[2] - (horiz * cosf(yaw_angle));
}

void effect_pulse_burst_init(EffectArcTrail *effect) {
    s32 duration;
    f32 step_speed;
    s32 angle_idx;
    f32 sin_pitch;
    f32 cos_pitch;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;

    duration = effect->duration;
    step_speed = effect->speed / (f32)duration;
    effect->timer = (u32)((duration * 2) + effect->hold_len);
    effect->speed = step_speed;

    angle_idx = (s32)((effect->rot[0] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    cos_pitch = sin_cos_table[angle_idx + 0x400];
    sin_pitch = sin_cos_table[angle_idx];

    vel_x = step_speed * cos_pitch * sin_pitch;
    vel_y = step_speed * sin_pitch;
    vel_z = step_speed * cos_pitch * cos_pitch;

    effect->vel[0] = vel_x;
    effect->vel[1] = vel_y;
    effect->vel[2] = vel_z;

    effect->pos[0] += vel_x * (f32)duration;
    effect->pos[1] += vel_y * (f32)duration;
    effect->pos[2] += vel_z * (f32)duration;

    effect->rot[0] = -effect->rot[0];
    effect->active = 0;
}

void effect_pulse_burst_update(EffectArcTrail *effect) {
    if ((u32)(effect->duration + effect->hold_len) < effect->timer) {
        effect->pos[0] -= effect->vel[0];
        effect->pos[1] -= effect->vel[1];
        effect->pos[2] -= effect->vel[2];
    }
    if (effect->timer < (u32)effect->duration) {
        effect->pos[0] += effect->vel[0];
        effect->pos[1] += effect->vel[1];
        effect->pos[2] += effect->vel[2];
    }
}
