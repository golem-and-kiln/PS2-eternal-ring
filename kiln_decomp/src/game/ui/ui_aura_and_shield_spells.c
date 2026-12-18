/* Release aura, target-locked aura, and shield spell state handlers and particle emitters. */
#include "common.h"
#include "ui/ui_aura_and_shield_spells.h"
#include <stdlib.h>

void ui_release_aura_update(UiAuraShieldSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiAuraShieldVec4 work_scale;
    UiAuraShieldVec4 work_color;
    f32 spark_scale;
    f32 radial_dist;
    f32 next_yaw;
    s32 angle_idx;

    work_scale = wind_spell_unit_vec;
    work_color = effect_color_127_vec4;

    if (spell->max_timer != 0) {
        spell->timer = 1U;
        return;
    }

    spell->timer = 2U;
    if ((game_frame_counter & 1U) == 0U) {
        return;
    }

    effect_particle_params.life = 0x50;
    effect_particle_params.fade = 0xA;
    effect_particle_params.param_08 = 0x14D;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_00 = 2.0f;

    spark_scale = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) + 0.5f;
    work_rot[0] = 0.0f;
    work_scale.vec[0] = spark_scale;
    work_scale.vec[1] = spark_scale;
    work_scale.vec[2] = spark_scale;
    effect_particle_extra.param_10 = spark_scale / (f32)effect_particle_params.life;

    work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) - PI;
    work_rot[2] = 0.0f;
    work_rot[3] = 0.0f;

    radial_dist = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 100.0f) + 50.0f;
    angle_idx = (s32)((work_rot[1] * 4096.0f) / TWO_PI) & 0xFFF;

    Vector_Copy(work_pos, spell->pos);
    work_pos[2] -= radial_dist * sin_cos_table[angle_idx + 0x400];
    work_pos[0] -= radial_dist * sin_cos_table[angle_idx];
    work_pos[1] -= 50.0f;

    work_rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * -0.7853982f;
    next_yaw = spell->rot[1] + PI;
    if (next_yaw > PI) {
        next_yaw -= TWO_PI;
    } else if (next_yaw < -PI) {
        next_yaw -= -TWO_PI;
    }
    work_rot[1] = next_yaw;

    work_rot[2] = PI - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI);
    work_rot[3] = 0.0f;

    switch (game_frame_counter & 3U) {
        case 1U:
            menu_spell_get_palette_color(work_color.vec, 4, 1.0f);
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0125f);
            effect_spawn_particle(0x56, 0x37, work_pos, work_rot, work_scale.vec, work_color.vec);
            break;
        case 3U:
            effect_particle_extra.color[2] = 0.04f;
            work_color.vec[0] = 128.0f;
            work_color.vec[1] = 128.0f;
            work_color.vec[2] = 32.0f;
            effect_particle_extra.color[0] = 0.16f;
            effect_particle_extra.color[1] = 0.16f;
            Vector_Scale(work_scale.vec, work_scale.vec, 0.5f);
            effect_spawn_particle(0x22, 0x37, work_pos, work_rot, work_scale.vec, work_color.vec);
            break;
        default:
            break;
    }
}

void ui_target_aura_init(UiAuraShieldSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->max_timer = 0xC8;
    spell->flags |= 0x10000U;
    spell->active_flag = 1;
    spell->timer = 0xC8U;
    spell->sub_timer = 0;
    spell->state = 0;
}

void ui_target_aura_update(UiAuraShieldSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiAuraShieldVec4 work_scale;
    UiAuraShieldVec4 work_color;
    f32 charge_scale;

    work_scale = wind_spell_unit_vec;
    work_color = wind_spell_gray_color;

    charge_scale = spell->charge_scale;
    if (charge_scale <= 0.0f) {
        spell->timer = 1U;
        return;
    }

    if (charge_scale >= 1.0f) {
        ui_menu_effect_calc_pulse_scale(spell, work_scale.vec);
        if (ui_w36_j_spell_spawn_impact(spell) != 0) {
            return;
        }
    } else {
        if (ui_w36_j_spell_align_to_target(spell) != 0) {
            return;
        }
        charge_scale = spell->charge_scale;
        work_scale.vec[0] = charge_scale;
        work_scale.vec[1] = charge_scale;
        work_scale.vec[2] = charge_scale;
        if ((game_frame_counter % 6U) == 0U) {
            sound_ops_a_play_se_3d(0x20A, 0x480040, spell->pos, 2560.0f);
        }
    }

    work_rot[0] = PI - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI);
    work_rot[1] = PI - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI);
    work_rot[2] = PI - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI);
    menu_spell_get_palette_color(work_color.vec, 7, 1.0f);

    effect_particle_params.life = 1;
    work_color.vec[3] = 48.0f;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_spawn_particle(0x1E, 0xA, spell->pos, work_rot, work_scale.vec, work_color.vec);

    work_scale.vec[0] *= 1.75f;
    work_scale.vec[1] *= 1.75f;
    work_scale.vec[2] *= 1.75f;
    if ((game_frame_counter & 1U) == 0U) {
        menu_spell_get_palette_color(work_color.vec, 7, 1.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 7, 0.5f);
        effect_particle_params.life = 0x10;
        work_color.vec[3] = 128.0f;
        effect_particle_extra.param_00 = 0.0f;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        effect_spawn_particle(0x20, 0x14, spell->pos, work_rot, work_scale.vec, work_color.vec);
    }
}

void ui_shield_spell_init(UiAuraShieldSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = 1;
    spell->timer = 0xAU;
    spell->sub_timer = 0;
    spell->state = 0;
}

void ui_shield_spell_charge_update(UiAuraShieldSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 5;
        effect_w29_b_spawn_spell(0xC, spell->pos, spell->rot, spell->kind, 0U);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x209, 0x42007F, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0xC9;
        spell->timer = 0xC9U;
    }
}

void ui_shield_spell_fly_update(UiAuraShieldSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiAuraShieldVec4 work_scale;
    UiAuraShieldVec4 work_color;
    f32 fade_out_scale;
    f32 fade_in_scale;
    f32 double_fade;
    f32 body_scale;
    f32 next_yaw;
    f32 palette_scale;
    s32 hit_flags;

    work_scale = wind_spell_triple_scale;
    work_color = wind_spell_gray_color;

    if (spell->timer < 0xAAU) {
        fade_out_scale = 1.0f;
    } else {
        fade_out_scale = (f32)(0xC8U - spell->timer) / 30.0f;
    }

    if (spell->timer < 0x1EU) {
        fade_in_scale = (f32)spell->timer / 30.0f;
    } else {
        fade_in_scale = 1.0f;
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (spell->timer >= 0x1FU) {
        hit_flags = effect_check_spell_hit(spell, 2, 1.0f);
        if (hit_flags != 0) {
            switch (hit_flags) {
                case 0x1:
                case 0x100:
                case 0x200:
                    sound_ops_a_play_se_3d(0x1FA, 0x3C006C, spell->pos, 4096.0f);
                    spell->timer = 0x1FU;
                    spell->state = 2;
                    spell->active_flag = 0;
                    break;
                default:
                    break;
            }
            return;
        }
    }

    double_fade = fade_out_scale + fade_out_scale;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.ctrl.bytes[2] |= 4U;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    work_scale.vec[0] = double_fade;
    work_scale.vec[1] = double_fade;
    work_scale.vec[2] = double_fade;
    menu_spell_get_palette_color(work_color.vec, 8, fade_in_scale * 0.25f);
    effect_spawn_particle(0x8B, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl.bytes[2] |= 4U;
    effect_particle_params.fade = 0;
    menu_spell_get_palette_color(work_color.vec, 0, 1.0f);
    Vector_Scale(work_color.vec, work_color.vec, fade_in_scale);
    body_scale = fade_out_scale * 1.3f;
    work_scale.vec[0] = body_scale;
    work_scale.vec[1] = body_scale;
    work_scale.vec[2] = body_scale;
    work_rot[0] = PI - (((f32)(game_frame_counter % 12U) * TWO_PI) / 12.0f);
    work_rot[1] = PI - (((f32)(game_frame_counter % 7U) * TWO_PI) / 7.0f);
    work_rot[2] = 0.0f;
    effect_spawn_particle(0xA0, 0xA, spell->pos, work_rot, work_scale.vec, work_color.vec);

    work_rot[0] = -work_rot[0];
    next_yaw = work_rot[1] + PI;
    if (next_yaw > PI) {
        next_yaw -= TWO_PI;
    } else if (next_yaw < -PI) {
        next_yaw -= -TWO_PI;
    }
    work_rot[1] = next_yaw;
    effect_spawn_particle(0xA0, 0xA, spell->pos, work_rot, work_scale.vec, work_color.vec);

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 0xC;
    effect_particle_params.ctrl.bytes[2] |= 4U;
    effect_particle_params.fade = 3;
    work_scale.vec[0] = fade_out_scale * 5.0f;
    work_scale.vec[1] = double_fade;
    work_scale.vec[2] = 0.0f;
    effect_particle_extra.param_10 = 0.02454369328916073f;
    palette_scale = fade_in_scale * 0.7f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, palette_scale);
    menu_spell_get_palette_color(work_color.vec, 0, fade_in_scale);
    effect_spawn_particle(1, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 0x19;
    effect_particle_params.ctrl.bytes[2] |= 4U;
    effect_particle_params.fade = 5;
    effect_particle_extra.param_10 = 0.02454369328916073f;
    work_scale.vec[0] = fade_out_scale * 3.0f;
    work_scale.vec[1] = fade_out_scale;
    work_scale.vec[2] = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 8, palette_scale);
    menu_spell_get_palette_color(work_color.vec, 8, fade_in_scale);
    effect_spawn_particle(4, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);
}
