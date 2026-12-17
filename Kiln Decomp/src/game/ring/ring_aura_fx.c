/* Ring spell aura crescent, slash spark, ground sigil, ring burst, and spin ring effects. */
#include "common.h"
#include "ring/ring_aura_fx.h"
#include <math.h>
#include <stdlib.h>

#define RING_AURA_RAND_SCALE (1.0f / 65536.0f)

static f32 ring_aura_wrap_angle(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle -= -6.2831854820251465f;
    }
    return angle;
}

void ring_aura_fx_emit_crescent_pair(RingAuraFxSpell *spell) {
    RingAuraFxVec4 vel;
    RingAuraFxVec4 scale;
    RingAuraFxVec4 color;

    vel = ring_aura_half_pi_rot_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    if ((game_frame_counter & 3U) != 0U) {
        return;
    }

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 20.0f;
    effect_spawn_particle(0x29, 0x12, spell->pos, spell->rot, scale.vec, color.vec);

    effect_particle_params.life = 0x60;
    effect_particle_params.fade = 0x10;
    effect_particle_params.ctrl.raw = 0;
    vel.vec[0] = ring_aura_wrap_angle(-(spell->rot[0] + 1.5707963705062866f));
    vel.vec[1] = ring_aura_wrap_angle(spell->rot[1] + 3.1415927410125732f);
    vel.vec[2] = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 2, 1.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 4.0f;
    effect_spawn_particle(0x39, 0x12, spell->pos, vel.vec, scale.vec, color.vec);
}

void ring_aura_fx_spawn_slash_sparks(RingAuraFxSpell *spell) {
    RingAuraFxVec4 vel;
    RingAuraFxVec4 scale;
    RingAuraFxVec4 color;
    s32 count;

    vel = ring_aura_half_pi_rot_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.life = 0x60;
    effect_particle_params.fade = 0x10;
    effect_particle_params.ctrl.raw = 0;
    Vector_Copy(vel.vec, spell->rot);
    vel.vec[0] = -vel.vec[0];
    vel.vec[1] = ring_aura_wrap_angle(vel.vec[1] + 3.1415927410125732f);

    count = 2;
    do {
        count--;
        vel.vec[0] = (f32)((f64)vel.vec[0] - (ring_aura_jitter_base_dp - ((f64)((f32)(rand() & 0xFFFF) * RING_AURA_RAND_SCALE) * ring_aura_jitter_span_dp)));
        vel.vec[1] = (f32)((f64)vel.vec[1] - (ring_aura_jitter_base_dp - ((f64)((f32)(rand() & 0xFFFF) * RING_AURA_RAND_SCALE) * ring_aura_jitter_span_dp)));
        vel.vec[2] = 0.0f;
        scale.vec[0] = 2.0f;
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * RING_AURA_RAND_SCALE) + 2.5f;
        effect_particle_extra.param_00 = 10.0f;
        effect_particle_extra.param_04 = -0.05f;
        effect_particle_extra.param_08 = 0.02454369328916073f;
        menu_spell_get_palette_color(effect_particle_extra.color, 2, 1.0f);
        menu_spell_get_palette_color(color.vec, 2, 0.5f);
        effect_spawn_particle(0x58, 0x14, spell->pos, vel.vec, scale.vec, color.vec);
    } while (count >= 0);
}

void ring_aura_fx_spawn_ground_sigil(RingAuraFxSpell *spell) {
    f32 rot[4];
    RingAuraFxVec4 scale;
    RingAuraFxVec4 color;

    rot[0] = 0.0f;
    rot[1] = spell->rot[1];
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    scale = ring_pillar_scale_one_half_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.life = 0x12C;
    effect_particle_params.ctrl.bits.attr_flag_bit4 = 1;
    effect_particle_params.fade = 0;
    spell->active_slot = effect_spawn_particle(0x7B, 0xA, spell->pos, rot, scale.vec, color.vec);
}

void ring_aura_fx_spawn_snapped_sigil(RingAuraFxSpell *spell) {
    f32 rot[4];
    RingAuraFxVec4 scale;
    RingAuraFxVec4 color;

    rot[0] = 0.0f;
    rot[1] = spell->rot[1];
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    scale = ring_aura_scale_point_eight_vec4;
    color = effect_color_128_vec4;

    ring_cast_c_snap_pos_to_ground(spell->pos);
    effect_particle_params.life = 0xBE;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.bits.attr_flag_bit4 = 1;
    spell->active_slot = effect_spawn_particle(0x7A, 0xA, spell->pos, rot, scale.vec, color.vec);
}

static void ring_aura_emit_burst_wave(RingAuraFxSpell *spell, s32 particle_type, s32 count, s32 life, s32 fade, f32 speed_scale, RingAuraFxVec4 *scale, RingAuraFxVec4 *color) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 yaw;
    f32 size;
    s32 angle_idx;

    effect_particle_params.life = life;
    effect_particle_params.fade = fade;
    effect_particle_params.param_0C = (s32)spell->pos[1];
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.param_08 = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color->vec, 3, 1.0f);

    while (count > 0) {
        count--;
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * RING_AURA_RAND_SCALE * speed_scale) + speed_scale;
        vel[0] = ((f32)(rand() & 0xFFFF) * RING_AURA_RAND_SCALE * 0.3926991f) + 0.7853982f;
        yaw = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * RING_AURA_RAND_SCALE * 6.2831854820251465f);
        vel[1] = yaw;
        angle_idx = (s32)((yaw * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] -= sin_cos_table[angle_idx] * 50.0f;
        spawn_pos[2] -= sin_cos_table[angle_idx + 0x400] * 50.0f;
        size = ((f32)(rand() & 0xFFFF) * RING_AURA_RAND_SCALE * 4.0f) + 2.0f;
        scale->vec[2] = size;
        scale->vec[1] = size;
        scale->vec[0] = size;
        effect_particle_extra.param_10 = size / (f32)effect_particle_params.life;
        effect_spawn_particle(particle_type, 0x20, spawn_pos, vel, scale->vec, color->vec);
    }
}

void ring_aura_fx_spawn_ring_burst(RingAuraFxSpell *spell) {
    RingAuraFxVec4 scale;
    RingAuraFxVec4 color;

    scale = player_burst_flash_scale_vec4;
    color = effect_color_128_vec4;
    ring_aura_emit_burst_wave(spell, 0x59, 0x18, 0x50, 0xA, 10.0f, &scale, &color);
    ring_aura_emit_burst_wave(spell, 0x22, 0xC, 0x28, 5, 12.0f, &scale, &color);
}

void ring_aura_fx_emit_counter_spin_rings(RingAuraFxSpell *spell) {
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingAuraFxVec4 scale;
    RingAuraFxVec4 color;
    f32 pulse_scale;

    scale = player_burst_flash_scale_vec4;
    color = effect_color_128_vec4;
    pulse_scale = 1.0f;

    if (spell->timer >= 0x96U) {
        pulse_scale = sinf(((f32)(0xB4U - spell->timer) * 1.5707963705062866f) / 30.0f);
    } else if (spell->timer < 0x3DU) {
        pulse_scale = sinf(((f32)spell->timer * 1.5707963705062866f) / 60.0f);
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;

    vel[0] = 0.0f;
    vel[1] = 3.1415927410125732f - (((f32)(game_frame_counter & 0x1FFU) * 6.2831854820251465f) * 0.001953125f);
    vel[2] = 0.0f;
    scale.vec[1] *= pulse_scale;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    effect_spawn_particle(0x91, 0xA, spell->pos, vel, scale.vec, color.vec);

    vel[0] = 0.0f;
    vel[1] = (((f32)(game_frame_counter & 0x1FFU) * 6.2831854820251465f) * 0.001953125f) - 3.1415927410125732f;
    vel[2] = 0.0f;
    scale.vec[1] *= pulse_scale;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    effect_spawn_particle(0x92, 0xA, spell->pos, vel, scale.vec, color.vec);
}
