/* 2:1 and square sprite glow updates, spherical velocity setup, and gravity/color fade updates. */
#include "common.h"
#include "effect/effect_glow_and_gravity.h"
#include "math/vu0.h"
#include <stdlib.h>

static void effect_step_color_fade(EffectFx *effect, u32 fade_frame) {
    f32 inv_timer;
    f32 next_color;
    s32 i;

    if (fade_frame < effect->timer) {
        for (i = 0; i < 3; i++) {
            next_color = effect->color[i] + effect->color_step[i];
            effect->color[i] = (next_color < 255.0f) ? next_color : 255.0f;
        }
        return;
    }

    if (effect->timer == fade_frame) {
        inv_timer = 1.0f / (f32)effect->timer;
        for (i = 0; i < 3; i++) {
            effect->color_step[i] = effect->color[i] * inv_timer;
        }
    }

    for (i = 0; i < 3; i++) {
        next_color = effect->color[i] - effect->color_step[i];
        effect->color[i] = (next_color > 0.0f) ? next_color : 0.0f;
    }
}

static void effect_step_gravity_and_shrink(EffectFx *effect, f32 gravity_scale) {
    s32 i;

    effect->pos[0] -= effect->vel[0];
    effect->pos[1] -= effect->vel[1];
    effect->pos[2] -= effect->vel[2];
    effect->vel[1] -= ((f32)effect->variant / 1000.0f) * gravity_scale;
    for (i = 0; i < 3; i++) {
        if ((f64)(effect->scale[i] - effect->drag) > 0.0) {
            effect->scale[i] -= effect->drag;
        }
    }
}

static f32 effect_calc_jitter_x(const EffectFx *effect) {
    f32 rand_unit;

    rand_unit = (f32)(rand() & 0xFFFF) * 0.0000152587890625f * 64.0f;
    return (f32)effect->base_x + ((32.0f - rand_unit) * 16.0f * effect->scale[0]);
}

void effect_rect_glow_init(EffectFx *effect) {
    s32 half_size;
    f32 span;

    effect->timer = (u32)effect->variant;
    effect->scale[2] = effect->pos[0];
    effect->scale[3] = effect->pos[1];
    effect->active = 1;
    effect->flags |= 0x20;

    half_size = (s32)(effect->scale[0] * 128.0f);
    effect->pos[0] -= (f32)(half_size * 8);
    effect->pos[1] -= (f32)(half_size * 4);
    Vector_Copy(effect->rot, effect->pos);

    half_size = (s32)(effect->scale[0] * 128.0f);
    span = (f32)(effect->variant - effect->fade_start);
    effect->rot[0] += (f32)(half_size * 16);
    effect->rot[1] += (f32)(half_size * 8);
    effect->scale[1] = (effect->scale[1] - effect->scale[0]) / span;
    effect->color_step[0] = (effect->color_step[0] - effect->color[0]) / span;
    effect->color_step[1] = (effect->color_step[1] - effect->color[1]) / span;
    effect->color_step[2] = (effect->color_step[2] - effect->color[2]) / span;

    if (effect->base_x != 0) {
        effect->base_x = (s32)effect->pos[0];
    }
}

void effect_rect_glow_update(EffectFx *effect) {
    s32 half_size;
    s32 step_count;

    if (effect->base_x != 0) {
        effect->scale[2] = effect_calc_jitter_x(effect);
    }

    half_size = (s32)(effect->scale[0] * 128.0f);
    step_count = effect->step_count + effect->step_inc;
    effect->step_count = step_count;
    effect->scale[3] -= (f32)(step_count * 16);
    effect->pos[0] = effect->scale[2] - (f32)(half_size * 8);
    effect->pos[1] = effect->scale[3] - (f32)(half_size * 4);
    effect->scale[0] += effect->scale[1];
    effect->rot[0] = effect->pos[0] + (f32)(half_size * 16);
    effect->rot[1] = effect->pos[1] + (f32)(half_size * 8);

    if ((effect->sub.flags & 1) == 0) {
        effect_step_color_fade(effect, (u32)effect->fade_start);
    }
}

void effect_square_glow_update(EffectFx *effect) {
    s32 half_size;
    s32 step_count;
    f32 offset;

    if (effect->base_x != 0) {
        effect->pos[0] = effect_calc_jitter_x(effect);
    }

    half_size = (s32)(effect->scale[0] * 128.0f);
    step_count = effect->step_count + effect->step_inc;
    offset = (f32)(half_size * 16);
    effect->step_count = step_count;
    effect->scale[0] += effect->scale[1];
    effect->pos[1] -= (f32)(step_count * 16);
    effect->rot[1] = effect->pos[1] + offset;
    effect->rot[0] = effect->pos[0] + offset;

    if ((effect->sub.flags & 1) == 0) {
        effect_step_color_fade(effect, (u32)effect->fade_start);
    }
}

void effect_spherical_vel_init(EffectFx *effect) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;
    f32 cos_pitch;

    speed = effect->speed;
    effect->timer = (u32)effect->duration;
    pitch_idx = (s32)((effect->rot[0] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    yaw_idx = (s32)((effect->rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    cos_pitch = sin_cos_table[pitch_idx + 0x400];

    effect->step_inc = pitch_idx;
    effect->base_x = yaw_idx;
    effect->vel[0] = speed * cos_pitch * sin_cos_table[yaw_idx];
    effect->vel[1] = speed * sin_cos_table[pitch_idx];
    effect->active = 1;
    effect->vel[2] = speed * cos_pitch * sin_cos_table[yaw_idx + 0x400];
}

void effect_gravity_fade_update(EffectFx *effect) {
    effect_step_gravity_and_shrink(effect, 0.294f);
    effect_step_color_fade(effect, (u32)effect->hold_len);
}

void effect_spherical_vel_oriented_init(EffectFx *effect) {
    f32 pitch;
    f32 speed;
    f32 cos_pitch;
    s32 pitch_idx;
    s32 yaw_idx;

    pitch = effect->rot[0];
    speed = effect->speed;
    effect->timer = (u32)effect->duration;
    pitch_idx = (s32)((pitch * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    yaw_idx = (s32)((effect->rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    cos_pitch = sin_cos_table[pitch_idx + 0x400];

    effect->step_inc = pitch_idx;
    effect->base_x = yaw_idx;
    effect->vel[0] = speed * cos_pitch * sin_cos_table[yaw_idx];
    effect->vel[1] = speed * sin_cos_table[pitch_idx];
    effect->active = 0;
    effect->vel[2] = speed * cos_pitch * sin_cos_table[yaw_idx + 0x400];

    if ((effect->sub.flags & 0x100) == 0) {
        effect->rot[0] = pitch + 1.5707963705062866f;
    }
    effect->rot[0] = -effect->rot[0];
}

void effect_oriented_gravity_fade_update(EffectFx *effect) {
    effect_step_gravity_and_shrink(effect, 0.294f);
    effect_fx_orient_from_vel(effect);
    effect_hold_color_fade_update(effect);
}

void effect_hold_color_fade_update(EffectFx *effect) {
    effect_step_color_fade(effect, (u32)effect->hold_len);
}
