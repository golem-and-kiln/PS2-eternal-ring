/* Vortex spell core glow/orbit sparks and ring snare detonation/vortex/shatter VFX emitters. */
#include "common.h"
#include "ring/ring_vortex_and_snare_fx.h"
#include <stdlib.h>

#define RING_VORTEX_RAND_SCALE (1.0f / 65536.0f)
#define RING_VORTEX_PI 3.1415927410125732f
#define RING_VORTEX_TWO_PI 6.2831854820251465f

static f32 ring_vortex_rand_unit(void) {
    return (f32)(rand() & 0xFFFF) * RING_VORTEX_RAND_SCALE;
}

static s32 ring_vortex_angle_to_idx(f32 angle) {
    return (s32)((angle * 4096.0f) / RING_VORTEX_TWO_PI) & 0xFFF;
}

static f32 ring_vortex_wrap_angle(f32 angle) {
    if (angle > RING_VORTEX_PI) {
        angle -= RING_VORTEX_TWO_PI;
    } else if (angle < -RING_VORTEX_PI) {
        angle -= -RING_VORTEX_TWO_PI;
    }
    return angle;
}

static void ring_snare_emit_shatter_wave(f32 *pos, RingVortexSnareVec4 *scale, RingVortexSnareVec4 *color, s32 life,
                                         s32 count, f32 speed_base, f32 pitch_range, f32 pitch_base,
                                         f32 scale_range, f32 scale_base) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    s32 angle_idx;
    f32 particle_scale;
    s32 i;

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bits.attr_flag_bit4 = 1;
    effect_particle_params.life = life;
    effect_particle_params.fade = 0xF;
    effect_particle_params.param_08 = 0;
    effect_particle_params.param_0C = (s32)pos[1];
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color->vec, 4, 1.0f);

    for (i = 0; i < count; i++) {
        effect_particle_extra.param_00 = (ring_vortex_rand_unit() * 8.0f) + speed_base;
        vel[0] = (ring_vortex_rand_unit() * pitch_range) + pitch_base;
        vel[1] = RING_VORTEX_PI - (ring_vortex_rand_unit() * RING_VORTEX_TWO_PI);
        angle_idx = ring_vortex_angle_to_idx(vel[1]);
        vel[2] = RING_VORTEX_PI - (ring_vortex_rand_unit() * RING_VORTEX_TWO_PI);
        Vector_Copy(spawn_pos, pos);
        spawn_pos[0] -= sin_cos_table[angle_idx] * 224.0f;
        spawn_pos[2] -= sin_cos_table[angle_idx + 0x400] * 224.0f;
        effect_particle_extra.param_10 = 0.0f;
        particle_scale = (ring_vortex_rand_unit() * scale_range) + scale_base;
        scale->vec[0] = particle_scale;
        scale->vec[1] = particle_scale;
        scale->vec[2] = particle_scale * 0.5f;
        effect_spawn_particle(0x60, 0x20, spawn_pos, vel, scale->vec, color->vec);
    }
}

void map_vortex_emit_core_glow(RingVortexSnareSpell *spell, f32 pos_y, f32 scale_y, f32 color_scale) {
    f32 spawn_pos[4];
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 scale[4];
    RingVortexSnareVec4 color;

    spawn_pos[0] = spell->pos[0];
    spawn_pos[1] = pos_y;
    spawn_pos[2] = spell->pos[2];
    spawn_pos[3] = 1.0f;

    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;

    scale[0] = 5.0f;
    scale[1] = scale_y;
    scale[2] = 5.0f;
    scale[3] = 1.0f;

    vel[0] = 0.0f;
    vel[1] = RING_VORTEX_PI - ((f32)(game_frame_counter & 0x1FFU) * RING_VORTEX_TWO_PI * 0.001953125f);
    vel[2] = 0.0f;
    Vector_Scale(color.vec, color.vec, color_scale);
    effect_spawn_particle(0x90, 0xA, spawn_pos, vel, scale, color.vec);
}

void map_vortex_emit_orbit_sparks(RingVortexSnareSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingVortexSnareVec4 rot;
    RingVortexSnareVec4 scale;
    RingVortexSnareVec4 color;
    s32 angle_idx;
    f32 radius;

    rot = ring_aura_half_pi_rot_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bits.ctrl_hi_bit2 = 1;
    effect_particle_params.ctrl.bits.ctrl_hi_bit3 = 1;
    effect_particle_params.life = 0x1E;
    effect_particle_params.fade = 5;

    angle_idx = ring_vortex_angle_to_idx(RING_VORTEX_PI - (ring_vortex_rand_unit() * RING_VORTEX_TWO_PI));
    radius = ring_vortex_rand_unit() * 350.0f;
    spawn_pos[0] = spell->pos[0] - (radius * sin_cos_table[angle_idx]);
    spawn_pos[1] = spell->pos[1];
    spawn_pos[2] = spell->pos[2] - (radius * sin_cos_table[angle_idx + 0x400]);

    effect_particle_extra.param_00 = 10.0f;
    effect_particle_extra.param_04 = 6.0f;
    effect_particle_extra.param_08 = 0.0f;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 6.0f;

    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.5f);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);
    effect_spawn_particle(0x25, 0x14, spawn_pos, rot.vec, scale.vec, color.vec);
}

void ring_snare_spawn_detonate_fx(RingVortexSnareSpell *spell) {
    static const f32 wave_params[3][2] = {
        {20.0f, 16.0f},
        {28.0f, 12.0f},
        {32.0f, 8.0f},
    };
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingVortexSnareVec4 scale;
    RingVortexSnareVec4 color;
    s32 i;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.25f);
    menu_spell_get_palette_color(color.vec, 4, 0.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 30.0f;
    effect_spawn_particle(0x8B, 0x12, spell->pos, spell->rot, scale.vec, color.vec);

    for (i = 0; i < 0x30; i++) {
        effect_particle_params.life = 0x50;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl.raw = 0;
        effect_particle_extra.param_04 = 0.02f;
        effect_particle_extra.param_08 = 0.012271846644580364f;
        effect_particle_extra.param_00 = (ring_vortex_rand_unit() * 2.5f) + 3.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        scale.vec[0] = 3.0f;
        scale.vec[1] = 6.0f;
        vel[0] = ring_vortex_rand_unit() * 0.7853982f;
        vel[1] = RING_VORTEX_PI - (ring_vortex_rand_unit() * RING_VORTEX_TWO_PI);
        vel[2] = RING_VORTEX_PI - (ring_vortex_rand_unit() * RING_VORTEX_TWO_PI);
        effect_spawn_particle(0xC, 0x14, spell->pos, vel, scale.vec, color.vec);
    }

    vel[0] = 0.0f;
    vel[1] = ring_vortex_wrap_angle(spell->rot[1] + RING_VORTEX_PI);
    vel[2] = 0.0f;
    effect_particle_params.life = 0x50;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl.raw = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0f);
    menu_spell_get_palette_color(color.vec, 4, 1.5f);

    for (i = 0; i < 3; i++) {
        effect_particle_extra.param_00 = wave_params[i][0];
        effect_particle_extra.param_04 = wave_params[i][1];
        effect_particle_extra.param_08 = 0.0f;
        effect_spawn_particle(0x24, 0xB, spell->pos, vel, scale.vec, color.vec);
    }

    effect_particle_params.life = 0x1E;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    vel[0] = 0.0f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 0.0f);
    Vector_Copy(spawn_pos, spell->pos);
    spawn_pos[1] -= 5.0f;

    scale.vec[0] = 0.0f;
    scale.vec[1] = 1.0f;
    effect_spawn_particle(0x29, 0x12, spawn_pos, vel, scale.vec, color.vec);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 18.0f;
    effect_spawn_particle(0x29, 0x12, spawn_pos, vel, scale.vec, color.vec);
}

void ring_snare_spawn_vortex_fx(f32 *pos) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingVortexSnareVec4 scale;
    RingVortexSnareVec4 color;
    s32 angle_idx;
    f32 particle_scale;
    s32 i;

    scale = player_burst_flash_scale_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0xF;
    effect_particle_params.param_08 = 0;
    effect_particle_params.param_0C = (s32)pos[1];
    effect_particle_params.ctrl.raw = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 4, 0.0f);

    for (i = 0; i < 0xC; i++) {
        effect_particle_extra.param_00 = (ring_vortex_rand_unit() * 10.0f) + 16.0f;
        vel[0] = (ring_vortex_rand_unit() * 0.3926991f) + 1.1780972480773926f;
        vel[1] = RING_VORTEX_PI - (ring_vortex_rand_unit() * RING_VORTEX_TWO_PI);
        angle_idx = ring_vortex_angle_to_idx(vel[1]);
        Vector_Copy(spawn_pos, pos);
        spawn_pos[0] -= sin_cos_table[angle_idx] * 160.0f;
        spawn_pos[2] -= sin_cos_table[angle_idx + 0x400] * 160.0f;
        particle_scale = (ring_vortex_rand_unit() * 4.0f) + 2.0f;
        scale.vec[0] = particle_scale;
        scale.vec[1] = particle_scale;
        scale.vec[2] = particle_scale;
        effect_particle_extra.param_10 = particle_scale / (f32)effect_particle_params.life;
        effect_spawn_particle(0x57, 0x20, spawn_pos, vel, scale.vec, color.vec);
    }

    ring_snare_emit_shatter_wave(pos, &scale, &color, 0x3C, 0x18, 12.0f, 0.3926991f, 1.1780972480773926f, 2.0f, 1.0f);
}

void ring_snare_spawn_shatter_fx(f32 *pos) {
    RingVortexSnareVec4 scale;
    RingVortexSnareVec4 color;

    scale = player_burst_flash_scale_vec4;
    color = effect_color_128_vec4;
    ring_snare_emit_shatter_wave(pos, &scale, &color, 0x78, 0x20, 8.0f, 0.7853982f, 0.3926991f, 2.5f, 0.5f);
}
