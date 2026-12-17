/* Ring missile, beam fade, bolt charge, and target-snare spell lifecycle and state handlers. */
#include "common.h"
#include "ring/ring_missile_and_snare_spells.h"
#include <math.h>

static void ring_bolt_emit_charge_layer(RingProjSnareSpell *spell, s32 type_a, f32 charge_scale, s32 enable_flag_18) {
    RingProjSnareVec4 scale_vec;
    RingProjSnareVec4 color_vec;
    f32 pulse_phase;
    f32 pulse_scale;

    scale_vec = effect_scale_one_vec4;
    color_vec = effect_color_128_vec4;

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.raw = 0;
    if (enable_flag_18 != 0) {
        effect_particle_params.ctrl.bits.attr_flag_bit2 = 1;
    }
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    color_vec.vec[0] = 64.0f;
    color_vec.vec[1] = 128.0f;
    color_vec.vec[2] = 160.0f;

    pulse_phase = ((f32)(game_frame_counter & 0xFU) * 0.0625f * 6.2831854820251465f) + (-3.1415927410125732f);
    pulse_scale = ((sinf(pulse_phase) + 2.0f) * 0.25f) + 1.0f;
    scale_vec.vec[0] = pulse_scale;
    scale_vec.vec[1] = pulse_scale;
    scale_vec.vec[2] = pulse_scale;
    Vector_Scale(scale_vec.vec, scale_vec.vec, charge_scale);
    effect_spawn_particle(type_a, 9, spell->pos, spell->rot, scale_vec.vec, color_vec.vec);
}

void ring_missile_spell_init(RingProjSnareSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = 1;
    spell->timer = 0xAU;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->phase_timer = 0;
}

void ring_missile_charge_state(RingProjSnareSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        spell->state = 1;
        spell->max_timer = 0x8D;
        spell->timer = 0x8DU;
        sound_ops_a_play_se_3d(0x1FB, 0x3C006C, spell->pos, 2560.0f);
    }
}

void ring_missile_fly_state(RingProjSnareSpell *spell) {
    s32 hit_result;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit_result = effect_check_spell_hit(spell, 2, 0.0f);
    switch (hit_result) {
    case 0x100:
    case 0x200:
    case 1:
        sound_ops_a_play_se_3d(0x200, 0x48006C, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x48006C, spell->pos, 2560.0f);
        spell->timer = 0x3DU;
        spell->state = 2;
        spell->active_flag = 0;
        break;
    case 0:
        ring_shield_vfx_emit_gyro_rings(spell);
        ring_cast_b_emit_charge_ring(spell);
        break;
    }
}

void ring_beam_fade_state(RingProjSnareSpell *spell) {
    RingProjSnareVec4 scale_vec;
    RingProjSnareVec4 color_vec;
    f32 fade_alpha;
    u32 timer;

    scale_vec = effect_scale_three_quarter_vec4;
    color_vec = effect_color_128_vec4;
    fade_alpha = (f32)spell->timer / 60.0f;
    timer = spell->timer;

    if (timer < 0x3DU) {
        color_vec.vec[0] = 16.0f;
        color_vec.vec[1] = 0.0f;
        color_vec.vec[2] = 24.0f;
        if (timer >= 0x1EU) {
            effect_w33_c_spawn_camera_flash(color_vec.vec, (f32)(0x3CU - timer) / 30.0f);
        } else {
            effect_w33_c_spawn_camera_flash(color_vec.vec, (f32)timer / 30.0f);
        }
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;
    ring_w50_g_update_orbit_pos(spell, 0);
    Vector_Scale(color_vec.vec, color_vec.vec, fade_alpha);
    effect_spawn_particle(0x8A, 0xA, spell->pos, spell->rot, scale_vec.vec, color_vec.vec);

    if (spell->timer == 0x3CU) {
        ring_shield_vfx_spawn_sphere_burst(spell);
        effect_w29_b_set_active_actor_marks(0xF0);
    }
}

void ring_bolt_spell_init(RingProjSnareSpell *spell) {
    f32 cos_pitch;

    effect_w46_e_bind_spell_target(spell);
    cos_pitch = cosf(spell->rot[0]);
    spell->pos[0] -= (sinf(spell->rot[1]) * 32.0f) * cos_pitch;
    spell->pos[1] -= sinf(spell->rot[0]) * 32.0f;
    spell->pos[2] -= (cosf(spell->rot[1]) * 32.0f) * cos_pitch;
    spell->active_flag = 1;
    spell->max_timer = 0x3C;
    spell->timer = 0x3CU;
    spell->sub_timer = 0;
    spell->state = 0;
}

void ring_bolt_charge_state(RingProjSnareSpell *spell) {
    f32 charge_scale;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (effect_check_spell_hit(spell, 2, 0.5f) != 0) {
        spell->state = 1;
        spell->timer = 2U;
        return;
    }

    charge_scale = 1.0f;
    if (spell->timer < 0x11U) {
        charge_scale = (f32)spell->timer * 0.0625f;
    }

    ring_bolt_emit_charge_layer(spell, 0x21, charge_scale, 1);
    ring_bolt_emit_charge_layer(spell, 0x22, charge_scale, 0);
}

void ring_snare_charge_state(RingProjSnareSpell *spell) {
    f32 core_scale_a;
    f32 core_scale_b;

    if (spell->timer >= 0x3CU) {
        core_scale_a = (f32)(0xB4U - spell->timer) / 120.0f;
        core_scale_b = (f32)(0xB4U - spell->timer) / 120.0f;
    } else {
        core_scale_a = 1.0f;
        core_scale_b = 1.0f;
    }

    ring_spiral_vortex_emit_stacked_rings(spell, core_scale_a, core_scale_b);
    ring_spiral_vortex_emit_outer_column(spell, core_scale_a, core_scale_b);
    ring_spiral_vortex_emit_lightning_arc(spell, (f32)(0xB4U - spell->timer) / 180.0f);

    if (spell->timer == 1U) {
        ring_spiral_vortex_spawn_core_pillar(spell);
        ring_cast_k_hide_target(spell);
        ring_cast_k_release_target(spell);
        spell->state = 1;
        spell->timer = 0x5BU;
    }
}

void ring_snare_burst_state(RingProjSnareSpell *spell) {
    f32 flash_color[4];
    f32 core_scale;
    u32 timer;
    s32 hit_flags;

    core_scale = 1.0f;
    timer = spell->timer;

    if (timer >= 0x26U) {
        if ((u32)(timer - 0x26U) < 0x20U) {
            core_scale = (f32)(timer - 0x26U) * 0.03125f;
        }
        ring_spiral_vortex_emit_stacked_rings(spell, 1.0f, core_scale);
        ring_spiral_vortex_emit_outer_column(spell, 1.0f, 1.0f);
    } else {
        ring_spiral_vortex_emit_outer_column(spell, 1.0f, (f32)timer / 38.0f);
    }

    ring_spiral_vortex_emit_lightning_arc(spell, 1.0f);
    ring_cast_k_release_target(spell);
    ring_bolt_spawn_sky_strike(spell);

    if ((u32)(spell->timer - 0x42U) < 5U) {
        ring_bolt_spawn_impact_burst(spell);
    }

    if (spell->timer == 0x46U) {
        ring_spiral_vortex_spawn_detonate_flash(spell);
        ring_bolt_spawn_triple_flash(spell);
        sound_ops_a_play_se_3d(0x216, 0x3C006C, spell->pos, 2560.0f);
    }

    timer = spell->timer;
    if (timer < 0x41U) {
        flash_color[0] = 128.0f;
        flash_color[1] = 128.0f;
        flash_color[2] = 128.0f;
        flash_color[3] = 128.0f;
        if (timer >= 0x30U) {
            effect_w33_c_spawn_camera_flash(flash_color, (f32)(0x40U - timer) * 0.0625f);
        } else {
            effect_w33_c_spawn_camera_flash(flash_color, 1.0f);
        }
    }

    if (spell->timer == 0x46U) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit_flags = effect_check_spell_hit(spell, 4, 3.0f);
        if ((hit_flags & 0x201) != 0) {
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        }
    }

    if (spell->timer == 0x5AU) {
        sound_ops_a_play_se_3d(0x212, 0x30007F, spell->pos, 2560.0f);
    }

    if (spell->timer == 1U) {
        spell->state = 2;
        spell->timer = 0x41U;
    }
}
