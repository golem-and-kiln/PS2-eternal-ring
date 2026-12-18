/* Prism bolt impact and prism wave spell state handlers and particle emitters. */
#include "common.h"
#include "ui/ui_prism_wave_spells.h"
#include <math.h>
#include <stdlib.h>

void ui_prism_bolt_impact_update(UiPrismWaveSpell *spell) {
    f32 work_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiPrismWaveVec4 scale;
    UiPrismWaveVec4 color;
    f32 radius;
    f32 horiz_radius;
    s32 count;
    s32 palette_index;

    scale = wind_spell_triple_scale;
    color = wind_spell_gray_color;

    if (spell->timer == 0x1EU) {
        effect_particle_params.life = 0x1C;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 124.0f;
        effect_particle_extra.color[2] = 108.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = 8.0f;
        color.vec[0] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[2] = 0.0f;
        for (count = 3; count >= 0; count--) {
            work_rot[0] = (f32)((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI) + wind_spell_neg_half_pi);
            work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) - PI;
            work_rot[2] = 0.0f;
            effect_spawn_particle(0x29, 0x12, spell->pos, work_rot, scale.vec, color.vec);
        }
    }

    effect_particle_params.life = 0x60;
    effect_particle_params.param_0C = 0xF423F;
    effect_particle_params.fade = 0x20;
    effect_particle_params.param_08 = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = 4.0f;
    scale.vec[1] = 4.0f;
    scale.vec[2] = 4.0f;
    palette_index = rand() % 6;
    menu_spell_get_palette_color(color.vec, palette_index, 1.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, palette_index, 0.01f);
    effect_particle_extra.param_10 = 0.08f;
    effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f) + 4.0f;
    work_rot[0] = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * wind_spell_three_quarter_pi) +
                        wind_spell_neg_quarter_pi);
    work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) - PI;
    effect_spawn_particle(0x65, 0x20, spell->pos, work_rot, scale.vec, color.vec);

    if ((spell->timer & 3U) == 0U) {
        scale.vec[0] = 0.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 0xA;
        effect_particle_extra.param_10 = 0.0f;
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f) + 8.0f;
        palette_index = rand() % 6;
        menu_spell_get_palette_color(color.vec, palette_index, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, palette_index, 1.0f);
        Vector_Copy(work_pos, spell->pos);
        work_rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        work_rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        radius = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f) + 32.0f;
        scale.vec[2] = radius;
        horiz_radius = radius * cosf(work_rot[0]);
        work_pos[0] -= horiz_radius * sinf(work_rot[1]);
        work_pos[1] -= radius * sinf(work_rot[0]);
        work_pos[2] -= (radius * cosf(work_rot[0])) * cosf(work_rot[1]);
        effect_particle_params.life = (rand() % 5) + 0xF;
        effect_spawn_particle(1, 0x10, work_pos, work_rot, scale.vec, color.vec);
    }
}

void ui_prism_wave_charge_update(UiPrismWaveSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 4;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1775, 0x3C006C, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0xC9;
        spell->timer = 0xC9U;
    }
}

void ui_prism_wave_fly_update(UiPrismWaveSpell *spell) {
    UiPrismWaveVec4 scale;
    UiPrismWaveVec4 color;

    scale = prism_wave_fly_scale_vec4;
    color = prism_wave_fly_color_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (effect_check_spell_hit(spell, 2, 1.0f) != 0) {
        spell->state = 2;
        spell->timer = 0x3DU;
        sound_ops_a_play_se_3d(0x1776, 0x3C006C, spell->pos, 2560.0f);
        return;
    }

    if (spell->timer < 0xBFU) {
        scale.vec[2] = 1.0f;
    } else {
        scale.vec[2] = (f32)(0xC8U - spell->timer) / 10.0f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    effect_spawn_particle(0xA2, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}

void ui_prism_wave_impact_update(UiPrismWaveSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiPrismWaveVec4 scale;
    UiPrismWaveVec4 color;
    f32 angle;
    s32 i;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    if (spell->timer == 0x3CU) {
        effect_w29_b_set_spell_faction(spell, 0);
    }

    effect_particle_params.life = 0x3C;
    effect_particle_extra.param_00 = 3.0f;
    effect_particle_extra.param_10 = 0.01f;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[2] = 1.0f;
    scale.vec[1] = 1.0f;
    scale.vec[0] = 1.0f;
    work_rot[1] = 0.0f;
    work_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.7853982f) + 1.9634955f;
    color.vec[0] = 128.0f;
    color.vec[3] = 64.0f;
    color.vec[2] = 128.0f;
    color.vec[1] = 128.0f;
    work_rot[2] = PI - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI);
    effect_spawn_particle(5, 0x27, spell->pos, work_rot, scale.vec, color.vec);

    if (spell->timer >= 0x3CU) {
        effect_particle_params.life = 0xC;
        effect_particle_params.fade = 4;
        effect_particle_params.ctrl = 0;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = 7.2f;
        effect_spawn_particle(0x9E, 0x10, spell->pos, work_rot, scale.vec, color.vec);

        effect_particle_extra.param_04 = 0.0f;
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_00 = 15.0f;
        scale.vec[0] = 1.0f;
        scale.vec[1] = 1.0f;
        scale.vec[2] = 1.0f;
        scale.vec[3] = 1.0f;
        work_rot[0] = 0.0f;
        work_rot[1] = 0.0f;
        work_rot[3] = 1.0f;
        menu_spell_get_palette_color(color.vec, 4, 1.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0f);

        for (i = 0; i < 0x18; i++) {
            angle = (((f32)i / 24.0f) * TWO_PI) + (-HALF_PI);
            if (angle > PI) {
                angle -= TWO_PI;
            } else if (angle < -PI) {
                angle -= -TWO_PI;
            }
            work_rot[2] = angle;
            effect_spawn_particle(0x25, 0xC, spell->pos, work_rot, scale.vec, color.vec);
        }
    }
}

void ui_prism_palette_wave_charge_update(UiPrismWaveSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = spell->palette_index;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer == 1U) {
        sound_ops_a_play_se_3d(0x1775, 0x34007F, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0xC9;
        spell->timer = 0xC9U;
    }
}

void ui_prism_palette_wave_fly_update(UiPrismWaveSpell *spell) {
    UiPrismWaveVec4 scale;
    UiPrismWaveVec4 color;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (effect_check_spell_hit(spell, 2, 1.0f) != 0) {
        spell->state = 2;
        spell->timer = 0x3DU;
        sound_ops_a_play_se_3d(0x1776, 0x430050, spell->pos, 2560.0f);
        return;
    }

    if (spell->timer < 0xBFU) {
        scale.vec[2] = 1.0f;
    } else {
        scale.vec[2] = (f32)(0xC8U - spell->timer) / 10.0f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    menu_spell_get_palette_color(color.vec, spell->palette_index, 1.5f);
    Vector_Scale(scale.vec, scale.vec, 2.5f);
    effect_spawn_particle(0xA1, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}

void ui_prism_palette_wave_impact_update(UiPrismWaveSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiPrismWaveVec4 scale;
    UiPrismWaveVec4 color;
    f32 angle;
    s32 i;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    if (spell->timer >= 0x3CU) {
        effect_w29_b_set_spell_faction(spell, 0);
        effect_particle_params.life = 0xC;
        effect_particle_params.fade = 4;
        effect_particle_params.ctrl = 0;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = 7.2f;
        effect_spawn_particle(0x9E, 0x10, spell->pos, work_rot, scale.vec, color.vec);

        effect_particle_extra.param_04 = 0.0f;
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_00 = 15.0f;
        scale.vec[0] = 1.0f;
        scale.vec[1] = 1.0f;
        scale.vec[2] = 1.0f;
        scale.vec[3] = 1.0f;
        work_rot[0] = 0.0f;
        work_rot[1] = 0.0f;
        work_rot[3] = 1.0f;
        menu_spell_get_palette_color(color.vec, spell->palette_index, 1.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, spell->palette_index, 0.0f);

        for (i = 0; i < 0x18; i++) {
            angle = (((f32)i / 24.0f) * TWO_PI) + (-HALF_PI);
            if (angle > PI) {
                angle -= TWO_PI;
            } else if (angle < -PI) {
                angle -= -TWO_PI;
            }
            work_rot[2] = angle;
            effect_spawn_particle(0x25, 0xC, spell->pos, work_rot, scale.vec, color.vec);
        }
    }
}
