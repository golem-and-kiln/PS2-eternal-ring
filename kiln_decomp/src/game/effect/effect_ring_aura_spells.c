/* Ring aura and halo orb spell initialization, flight oscillation, hit detection, and burst particle emitters. */
#include "common.h"
#include "effect/effect_ring_aura_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_ring_aura_spell_init(EffectRingAuraSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectRingAuraVec4 work_scale;
    EffectRingAuraVec4 work_color;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    effect_particle_extra.param_00 = 2.0f;
    effect_particle_params.life = 0x28;
    effect_particle_extra.color[2] = 48.0f;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.color[0] = 32.0f;
    effect_particle_extra.color[1] = 96.0f;

    work_scale.vec[0] = 1.0f;
    work_scale.vec[1] = 1.0f;
    work_scale.vec[2] = 1.0f;
    work_scale.vec[3] = 1.0f;
    work_color.vec[0] = 24.0f;
    work_color.vec[1] = 64.0f;
    work_color.vec[2] = 36.0f;

    for (i = 0; i < 0x10; i++) {
        work_vel[2] = ((f32)i * 6.2831854820251465f) * 0.0625f;
        effect_spawn_particle(0xC, 0xC, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    spell->timer = 0x79U;
    spell->state = 1;
}

void effect_ring_aura_fly_update(EffectRingAuraSpell *spell) {
    EffectRingAuraVec4 work_scale;
    EffectRingAuraVec4 work_color;
    f32 bob_offset;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (effect_check_spell_hit(spell, 2, 0.7f) != 0) {
        spell->state = 2;
        spell->timer = 0x3DU;
        sound_ops_a_play_se_3d(0x200, 0x430050, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x430050, spell->pos, 2560.0f);
        return;
    }

    bob_offset = 2.0f * sinf(((f32)(game_frame_counter & 0x3FU) * 0.015625f) * 6.2831854820251465f);
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.ctrl.bytes[2] |= 0x10U;
    spell->pos[1] += bob_offset;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;

    work_color.vec[0] = 128.0f;
    work_color.vec[1] = 80.0f;
    work_color.vec[2] = 46.0f;
    work_color.vec[3] = 128.0f;
    work_scale.vec[0] = 0.2f;
    work_scale.vec[1] = 0.2f;
    work_scale.vec[2] = 0.2f;
    effect_spawn_particle(0x47, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);

    if (spell->timer == 1U) {
        spell->state = 2;
        spell->timer = 0x3DU;
        sound_ops_a_play_se_3d(0x200, 0x430050, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x430050, spell->pos, 2560.0f);
    }
}

void effect_ring_aura_burst_update(EffectRingAuraSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectRingAuraVec4 work_scale;
    EffectRingAuraVec4 work_color;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if ((game_frame_counter % 60U) == 0U) {
        menu_spell_clear_extra(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 4, 0.5f);

    if (spell->timer == 0x3CU) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x1E;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 160.0f;
        effect_particle_extra.color[2] = 128.0f;
        work_color.vec[0] = 16.0f;
        work_color.vec[1] = 64.0f;
        work_color.vec[2] = 16.0f;

        for (i = 3; i >= 0; i--) {
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= 32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f);
            work_pos[1] -= 32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f);
            work_pos[2] -= 32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f);
            work_scale.vec[0] = 0.0f;
            work_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 4.0f) + 4.0f;
            effect_spawn_particle(0xC, 0x10, work_pos, spell->rot, work_scale.vec, work_color.vec);
        }

        for (i = 0x17; i >= 0; i--) {
            effect_particle_extra.param_00 = 4.0f;
            effect_particle_params.life = 0x18;
            effect_particle_params.param_08 = 0;
            effect_particle_params.fade = 8;
            effect_particle_params.param_0C = 0xF423F;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_10 = 0.02f;
            effect_particle_extra.color[0] = 0.33f;
            effect_particle_extra.color[1] = 1.0f;
            effect_particle_extra.color[2] = 0.33f;

            work_vel[0] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
            work_vel[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
            work_scale.vec[0] = 1.0f;
            work_scale.vec[1] = 1.0f;
            work_scale.vec[2] = 1.0f;
            work_color.vec[0] = 16.0f;
            work_color.vec[1] = 48.0f;
            work_color.vec[2] = 16.0f;
            effect_spawn_particle(0xA, 0x20, spell->pos, work_vel, work_scale.vec, work_color.vec);
        }
    }
}

void effect_halo_orb_fly_update(EffectRingAuraSpell *spell) {
    EffectRingAuraVec4 work_scale;
    EffectRingAuraVec4 work_color;
    f32 spin_angle;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (effect_check_spell_hit(spell, 2, 0.8f) != 0) {
        spell->state = 2;
        spell->timer = 0x12DU;
        sound_ops_a_play_se_3d(0x200, 0x2B006C, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x2B006C, spell->pos, 2560.0f);
        return;
    }

    spell->pos[1] += sinf(((f32)(game_frame_counter & 0x7FU) * 0.0078125f) * 6.2831854820251465f) * 0.5f;
    if (spell->timer == 1U) {
        spell->state = 2;
        spell->timer = 0x12DU;
        sound_ops_a_play_se_3d(0x200, 0x2B006C, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x2B006C, spell->pos, 2560.0f);
        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.fade = 0;

    spin_angle = (((f32)(game_frame_counter & 0x3FU) * 0.015625f) * 6.2831854820251465f) + (-3.1415927410125732f);
    effect_particle_extra.param_04 = spin_angle;
    effect_particle_extra.param_08 = spin_angle;
    effect_particle_extra.param_0C = 0.0f;
    menu_spell_get_palette_color(work_color.vec, 1, 1.0f);
    work_color.vec[3] = 128.0f;

    work_scale.vec[0] = 0.5f;
    work_scale.vec[1] = 0.5f;
    work_scale.vec[2] = 0.5f;
    effect_spawn_particle(0x3C, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);

    work_scale.vec[0] = 1.0f;
    work_scale.vec[1] = 1.0f;
    work_scale.vec[2] = 1.0f;
    effect_spawn_particle(0x22, 9, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    effect_spawn_particle(0x22, 9, spell->pos, spell->rot, work_scale.vec, work_color.vec);
}

void effect_halo_orb_burst_update(EffectRingAuraSpell *spell) {
    static const EffectHaloRingLayer ring_layers[5] = {
        { 0x3C,  60U, 4.0f },
        { 0x61,  96U, 4.5f },
        { 0x3C, 128U, 5.0f },
        { 0x61, 256U, 5.5f },
        { 0x3C, 384U, 6.0f }
    };
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectRingAuraVec4 work_scale;
    EffectRingAuraVec4 work_color;
    f32 scale_factor;
    f32 palette_scale;
    f32 layer_scale;
    s32 i;

    scale_factor = 1.0f;
    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if ((game_frame_counter % 40U) == 0U) {
        menu_spell_clear_extra(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 4, 0.4f);

    if (spell->timer >= 0x10FU) {
        scale_factor = (f32)(0x12CU - spell->timer) / 30.0f;
    }

    if (spell->timer < 0x3CU) {
        palette_scale = (f32)spell->timer / 240.0f;
    } else if (spell->timer >= 0xB5U) {
        palette_scale = (f32)(0x12CU - spell->timer) / 480.0f;
    } else {
        palette_scale = 0.25f;
    }

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    work_vel[0] = 0.0f;
    work_vel[2] = 0.0f;
    menu_spell_get_palette_color(work_color.vec, 1, palette_scale);

    for (i = 0; i < 5; i++) {
        layer_scale = scale_factor * ring_layers[i].scale_mult;
        work_scale.vec[0] = layer_scale;
        work_scale.vec[1] = layer_scale;
        work_scale.vec[2] = layer_scale;
        work_vel[1] = (((f32)(game_frame_counter % ring_layers[i].period) * 6.2831854820251465f)
                       / (f32)ring_layers[i].period) + (-3.1415927410125732f);
        effect_spawn_particle(ring_layers[i].type_a, 0xA, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    if (spell->timer == 0x12CU) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.fade = 0x1E;
        effect_particle_extra.param_10 = 0.0f;
        work_color.vec[0] = 16.0f;
        work_color.vec[2] = 16.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 1, 1.0f);
        work_color.vec[1] = 64.0f;

        for (i = 7; i >= 0; i--) {
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= 64.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 128.0f);
            work_pos[1] -= 64.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 128.0f);
            work_pos[2] -= 64.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 128.0f);
            work_scale.vec[0] = 0.0f;
            work_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 8.0f) + 6.0f;
            effect_spawn_particle(0xC, 0x10, work_pos, spell->rot, work_scale.vec, work_color.vec);
        }

        for (i = 0x17; i >= 0; i--) {
            effect_particle_extra.param_00 = 8.0f;
            effect_particle_params.life = 0x30;
            effect_particle_params.param_08 = 0;
            effect_particle_params.fade = 0x10;
            effect_particle_params.param_0C = 0xF423F;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_10 = 0.02f;
            effect_particle_extra.color[0] = 0.33f;
            effect_particle_extra.color[1] = 1.0f;
            effect_particle_extra.color[2] = 0.33f;

            work_vel[0] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
            work_vel[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
            work_scale.vec[0] = 1.0f;
            work_scale.vec[1] = 1.0f;
            work_scale.vec[2] = 1.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 1, 0.5f);
            effect_spawn_particle(0xA, 0x20, spell->pos, work_vel, work_scale.vec, work_color.vec);
        }
    }
}
