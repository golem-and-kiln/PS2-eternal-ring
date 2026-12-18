/* Map object particle burst/fade updates and spell vortex effect state machine. */
#include "common.h"
#include "map_object/mapobj_particle_fx.h"
#include <stdlib.h>

static void mapobj_particle_step_color_fade(MapObjActAEffect *effect) {
    u32 timer;
    u32 hold_len;
    f32 inv_timer;
    f32 channel;

    if ((effect->sub.flags & 1U) != 0U) {
        return;
    }

    timer = effect->timer;
    hold_len = (u32)effect->hold_len;
    if (hold_len < timer) {
        channel = effect->color[0] + effect->color_step[0];
        effect->color[0] = (channel < 255.0f) ? channel : 255.0f;
        channel = effect->color[1] + effect->color_step[1];
        effect->color[1] = (channel < 255.0f) ? channel : 255.0f;
        channel = effect->color[2] + effect->color_step[2];
        effect->color[2] = (channel < 255.0f) ? channel : 255.0f;
    } else {
        if (timer == hold_len) {
            inv_timer = 1.0f / (f32)timer;
            effect->color_step[2] = effect->color[2] * inv_timer;
            effect->color_step[0] = effect->color[0] * inv_timer;
            effect->color_step[1] = effect->color[1] * inv_timer;
        }
        channel = effect->color[0] - effect->color_step[0];
        effect->color[0] = (channel > 0.0f) ? channel : 0.0f;
        channel = effect->color[1] - effect->color_step[1];
        effect->color[1] = (channel > 0.0f) ? channel : 0.0f;
        channel = effect->color[2] - effect->color_step[2];
        effect->color[2] = (channel > 0.0f) ? channel : 0.0f;
    }
}

void mapobj_particle_burst_update(MapObjActAEffect *effect) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_scale[4];
    s32 is_branch;
    s32 pitch_idx;
    s32 yaw_idx;
    s32 effect_id;
    f32 radius;
    f32 horiz;

    is_branch = 0;

    if (effect->sub.bytes.mode != 0) {
        mapobj_act_a_spawn_burst(effect);
    }
    if (effect->timer != (u32)effect->step_count) {
        return;
    }

    while (1) {
        Vector_Copy(spawn_rot, effect->rot);
        spawn_rot[0] = effect->drag;
        pitch_idx = (s32)((spawn_rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
        yaw_idx = (s32)((spawn_rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
        Vector_Copy(spawn_pos, effect->pos);

        radius = effect->scale[2] * 49.0f;
        horiz = radius * sin_cos_table[pitch_idx + 0x400];
        spawn_pos[0] -= horiz * sin_cos_table[yaw_idx];
        spawn_pos[1] -= radius * sin_cos_table[pitch_idx];
        spawn_pos[2] -= horiz * sin_cos_table[yaw_idx + 0x400];

        if (mapobj_act_a_steer_toward(effect, spawn_pos, spawn_rot) != 0) {
            return;
        }

        spawn_scale[0] = 0.0f;
        spawn_scale[1] = 0.0f;
        spawn_scale[2] = 0.0f;
        spawn_scale[3] = 1.0f;
        item_w44_c_copy_block64(&effect->duration, &effect_particle_params);
        effect_id = mapobj_burst_effect_ids[effect->variant][rand() % 4];
        Vector_Copy(spawn_scale, effect->scale);

        if (is_branch != 0) {
            mapobj_act_a_offset_orbit_pos(effect, (MapObjActATarget *)&effect_particle_extra);
            spawn_scale[0] *= 0.5f;
            spawn_scale[1] *= 0.5f;
            if (spawn_scale[2] > 0.25f) {
                spawn_scale[2] *= 0.75f;
            }
        }

        effect_spawn_particle(effect_id, 0x2B, spawn_pos, spawn_rot, spawn_scale, effect->color);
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

void mapobj_particle_fade_height_update(MapObjActAEffect *effect) {
    s32 angle_idx;
    u32 flags;

    angle_idx = effect->base_x;
    effect->pos[0] -= effect->speed * sin_cos_table[angle_idx];
    effect->pos[2] -= effect->speed * sin_cos_table[angle_idx + 0x400];
    mapobj_act_a_update_height(effect);

    effect->rot[2] += effect->vel[1];
    effect->speed += effect->vel[0];
    if (effect->rot[2] > PI) {
        effect->rot[2] -= TWO_PI;
    } else if (effect->rot[2] < -PI) {
        effect->rot[2] -= -TWO_PI;
    }

    flags = effect->sub.flags;
    if ((flags & 2U) == 0U) {
        effect->scale[0] += effect->vel[2];
    }
    if ((flags & 4U) == 0U) {
        effect->scale[1] += effect->vel[2];
    }
    if ((flags & 8U) == 0U) {
        effect->scale[2] += effect->vel[2];
    }
    mapobj_particle_step_color_fade(effect);
}

void mapobj_particle_fade_init(MapObjActAEffect *effect) {
    s32 duration;
    f32 start_scale;
    f32 fade_steps;

    duration = effect->duration;
    start_scale = effect->scale[0];
    fade_steps = (f32)(duration - effect->hold_len);
    effect->timer = (u32)duration;
    effect->vel[2] = (effect->scale[1] - start_scale) / (f32)duration;
    effect->scale[3] = 1.0f;
    effect->scale[2] = start_scale;
    effect->scale[1] = start_scale;
    effect->active = 0;
    effect->color_step[0] = (effect->color_step[0] - effect->color[0]) / fade_steps;
    effect->color_step[1] = (effect->color_step[1] - effect->color[1]) / fade_steps;
    effect->base_x = (s32)((effect->vel[1] * 4096.0f) / TWO_PI) & 0xFFF;
    effect->color_step[2] = (effect->color_step[2] - effect->color[2]) / fade_steps;
}

void mapobj_particle_fade_update(MapObjActAEffect *effect) {
    s32 angle_idx;
    u32 flags;

    angle_idx = effect->base_x;
    effect->pos[0] -= effect->speed * sin_cos_table[angle_idx];
    effect->pos[2] -= effect->speed * sin_cos_table[angle_idx + 0x400];
    effect->speed += effect->vel[0];

    flags = effect->sub.flags;
    if ((flags & 2U) == 0U) {
        effect->scale[0] += effect->vel[2];
    }
    if ((flags & 4U) == 0U) {
        effect->scale[1] += effect->vel[2];
    }
    if ((flags & 8U) == 0U) {
        effect->scale[2] += effect->vel[2];
    }
    mapobj_particle_step_color_fade(effect);
}

void mapobj_vortex_init(MapObjActAEffect *effect) {
    f32 pitch_rad;
    f32 yaw_rad;
    f32 rise_vel;
    s32 rand_sample;
    u8 *magic_entry;

    effect->timer = 0xB4U;
    effect->active = 1;
    pitch_rad = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * PI) + (-HALF_PI);
    effect->rot[0] = pitch_rad;
    yaw_rad = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI) + (-PI);
    effect->rot[3] = 1.0f;
    effect->rot[2] = 0.0f;
    effect->duration = 0;
    effect->variant = 0;
    effect->speed = 0.0f;
    effect->rot[1] = yaw_rad;
    effect->base_x = (s32)((pitch_rad * 4096.0f) / TWO_PI) & 0xFFF;
    effect->sub.flags = (u32)((s32)((yaw_rad * 4096.0f) / TWO_PI) & 0xFFF);

    effect->vel[0] = (f32)((f64)(((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.001f) + 0.005);
    effect->vel[1] = 0.0f;
    effect->drag = 0.0f;
    effect->vel[2] = 0.0f;

    rand_sample = rand() & 0xFFFF;
    magic_entry = magic_info_table + (effect->hold_len << 7);
    rise_vel = (f32)((((f64)(s8)magic_entry[1] * 0.2) + (f64)((f32)rand_sample * (1.0f / 65536.0f))) * 0.5);
    effect->color_step[1] = rise_vel;
    effect->color_step[2] = (f32)((f64)(-rise_vel) / 60.0);
    menu_spell_get_palette_color(effect->color, (s8)magic_entry[0], 1.0f);
}

void mapobj_vortex_drop_update(MapObjActAEffect *effect) {
    MapObjActAVec4 target_pos;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 step;
    f32 horiz;

    target_pos = mapobj_vortex_origin;
    if (effect->timer >= 0x79U) {
        pitch_idx = effect->base_x;
        yaw_idx = (s32)effect->sub.flags;
        step = effect->color_step[1];
        horiz = step * sin_cos_table[pitch_idx + 0x400];
        effect->pos[0] -= horiz * sin_cos_table[yaw_idx];
        effect->pos[1] -= step * sin_cos_table[pitch_idx];
        effect->color_step[1] += effect->color_step[2];
        effect->pos[2] -= horiz * sin_cos_table[yaw_idx + 0x400];
    }

    if (effect->variant != 0) {
        if (effect->pos[1] <= -250.0f) {
            effect->timer = 2U;
            effect->speed -= effect->vel[0] * 3.0f;
            if (effect->speed <= (effect->vel[0] * 10.0f)) {
                effect->duration = 1;
                effect->timer = 0x80U;
                item_w44_c_aim_effect_xz(effect, target_pos.vec);
            }
        } else {
            effect->timer = 2U;
        }
    } else if (effect->timer >= 2U) {
        effect->speed += effect->vel[0];
    } else {
        effect->variant = 1;
        effect->timer = 2U;
    }

    effect->pos[1] -= effect->speed;
}

void mapobj_vortex_spiral_update(MapObjActAEffect *effect) {
    MapObjActAVec4 origin;
    s32 yaw_idx;

    origin = mapobj_vortex_origin;
    if (effect->vel[1] < 0.3926991f) {
        effect->vel[1] += effect->vel[2];
    }
    effect->rot[1] += effect->vel[1];
    yaw_idx = (s32)((effect->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    effect->sub.flags = (u32)yaw_idx;
    effect->pos[0] = origin.vec[0] + (effect->drag * sin_cos_table[yaw_idx]);
    effect->pos[2] = origin.vec[2] + (effect->drag * sin_cos_table[yaw_idx + 0x400]);

    if (effect->timer < 0x80U) {
        effect->drag = (f32)((f64)effect->drag * 0.92);
        effect->speed += effect->vel[0];
        effect->pos[1] += effect->speed;
        if (effect->pos[1] < -140.45f) {
            effect->timer = 2U;
        }
    }

    if (effect->timer == 1U) {
        effect->timer = 2U;
        effect->duration = 3;
    }
}

void mapobj_vortex_burst_emit(MapObjActAEffect *effect) {
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    MapObjActAVec4 spawn_scale;
    f32 spawn_color[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    u8 *magic_entry;
    s32 element;
    s32 tier;

    spawn_scale = mapobj_unit_vec4;

    effect_particle_extra.param_04 = 0.0f;
    effect_particle_params.tag_low = 0x24;
    effect_particle_params.tag_high = 0xC;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_08 = 0.0f;

    spawn_vel[0] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI) + (-PI);
    spawn_vel[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI) + (-PI);

    magic_entry = magic_info_table + (effect->hold_len << 7);
    element = (s8)magic_entry[0];
    tier = (s8)magic_entry[1];

    switch (tier) {
    case 0:
    case 1:
        spawn_scale.vec[0] = 0.0f;
        spawn_scale.vec[1] = (f32)(((f64)tier * 0.5) + 1.0);
        menu_spell_get_palette_color(spawn_color, element, 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, element, 0.5f);
        effect_spawn_particle(0x22, 0x10, effect->pos, spawn_vel, spawn_scale.vec, spawn_color);
        break;
    case 2:
    case 3:
        menu_spell_get_palette_color(spawn_color, element, 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, element, 0.75f);
        spawn_scale.vec[0] = 0.0f;
        spawn_scale.vec[1] = ((f32)(tier - 2) * 0.5f) + 1.25f;
        effect_spawn_particle(0x22, 0x10, effect->pos, spawn_vel, spawn_scale.vec, spawn_color);

        spawn_scale.vec[0] = 0.0f;
        spawn_scale.vec[1] = ((f32)(tier - 2) * 0.5f) + 1.75f;
        effect_spawn_particle(0x2A, 0x12, effect->pos, spawn_vel, spawn_scale.vec, spawn_color);
        break;
    case 4:
    case 5:
        menu_spell_get_palette_color(spawn_color, element, 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, element, 0.75f);
        spawn_scale.vec[0] = 0.0f;
        spawn_scale.vec[1] = (f32)(tier - 4) + 2.0f;
        effect_spawn_particle(0x22, 0x10, effect->pos, spawn_vel, spawn_scale.vec, spawn_color);

        menu_spell_get_palette_color(spawn_color, element, 0.2f);
        menu_spell_get_palette_color(effect_particle_extra.color, element, 1.5f);
        spawn_scale.vec[0] = 0.0f;
        spawn_scale.vec[1] = (f32)(tier - 4) + 2.0f;
        effect_spawn_particle(0x29, 0x12, effect->pos, spawn_vel, spawn_scale.vec, spawn_color);
        break;
    default:
        break;
    }
}
