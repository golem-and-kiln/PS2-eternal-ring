/* Wind blade, tornado, and cyclone spell update and particle emission handlers. */
#include "common.h"
#include "ui/ui_wind_spells.h"
#include <math.h>
#include <stdlib.h>

void ui_wind_blade_update(UiWindSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiWindSpellVec4 scale;
    UiWindSpellVec4 color;
    f32 next_scale;
    u32 phase_step;

    scale = wind_spell_unit_vec;
    color = wind_spell_white_color;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    ui_panel_c_step_wind_blade(spell);
    effect_check_spell_hit(spell, 2, 1.0f);
    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    phase_step = spell->timer % 20U;
    next_scale = spell->scale + 0.1f;
    spell->scale = next_scale;
    scale.vec[0] = next_scale;
    scale.vec[1] = next_scale;
    scale.vec[2] = next_scale;
    work_rot[2] = PI - (((f32)phase_step / 20.0f) * TWO_PI);
    effect_spawn_particle(4, 9, spell->pos, work_rot, scale.vec, color.vec);
}

void ui_tornado_charge_update(UiWindSpell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(0xC, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1F4, 0x34007F, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0xC9;
        spell->timer = 0xC9;
    }
}

void ui_tornado_fly_update(UiWindSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiWindSpellVec4 scale;
    UiWindSpellVec4 color;
    f32 fade_out_scale;
    f32 fade_in_scale;
    f32 double_fade;
    f32 body_scale;
    f32 next_yaw;
    f32 color_scale;
    s32 hit_flags;

    scale = wind_spell_triple_scale;
    color = wind_spell_gray_color;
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
                    spell->timer = 0x1F;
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
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = double_fade;
    scale.vec[1] = double_fade;
    scale.vec[2] = double_fade;
    menu_spell_get_palette_color(color.vec, 8, fade_in_scale * 0.25f);
    effect_spawn_particle(0x8B, 0xA, spell->pos, spell->rot, scale.vec, color.vec);

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    menu_spell_get_palette_color(color.vec, 0, 1.0f);
    Vector_Scale(color.vec, color.vec, fade_in_scale);
    body_scale = fade_out_scale * 1.3f;
    scale.vec[0] = body_scale;
    scale.vec[1] = body_scale;
    scale.vec[2] = body_scale;
    work_rot[0] = PI - (((f32)(game_frame_counter % 12U) * TWO_PI) / 12.0f);
    work_rot[1] = PI - (((f32)(game_frame_counter % 7U) * TWO_PI) / 7.0f);
    work_rot[2] = 0.0f;
    effect_spawn_particle(0xA0, 0xA, spell->pos, work_rot, scale.vec, color.vec);

    work_rot[0] = -work_rot[0];
    next_yaw = work_rot[1] + PI;
    if (next_yaw > PI) {
        next_yaw -= TWO_PI;
    } else if (next_yaw < -PI) {
        next_yaw -= -TWO_PI;
    }
    work_rot[1] = next_yaw;
    effect_spawn_particle(0xA0, 0xA, spell->pos, work_rot, scale.vec, color.vec);

    effect_particle_params.life = 0xF;
    effect_particle_params.fade = 3;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_10 = 0.024543693f;
    scale.vec[0] = fade_out_scale * 5.0f;
    scale.vec[1] = double_fade;
    scale.vec[2] = 0.0f;
    color_scale = fade_in_scale * 0.7f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, color_scale);
    menu_spell_get_palette_color(color.vec, 0, fade_in_scale);
    effect_spawn_particle(1, 0x10, spell->pos, spell->rot, scale.vec, color.vec);

    effect_particle_params.life = 0x19;
    effect_particle_params.fade = 5;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_10 = 0.024543693f;
    scale.vec[0] = fade_out_scale * 3.0f;
    scale.vec[1] = fade_out_scale;
    scale.vec[2] = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 8, color_scale);
    menu_spell_get_palette_color(color.vec, 8, fade_in_scale);
    effect_spawn_particle(4, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
}

void ui_tornado_impact_update(UiWindSpell *spell) {
    f32 work_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiWindSpellVec4 scale;
    UiWindSpellVec4 color;
    f32 radius;
    f32 horiz_radius;
    s32 count;

    scale = wind_spell_triple_scale;
    color = wind_spell_gray_color;

    if (spell->timer == 0x1E) {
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
        scale.vec[2] = 0.0f;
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
    effect_particle_params.fade = 0x20;
    effect_particle_params.param_08 = 0;
    effect_particle_params.param_0C = 0xF423F;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = 4.0f;
    scale.vec[1] = 4.0f;
    scale.vec[2] = 4.0f;
    color.vec[0] = 128.0f;
    color.vec[1] = 128.0f;
    color.vec[2] = 128.0f;
    for (count = 1; count >= 0; count--) {
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f) + 4.0f;
        effect_particle_extra.param_10 = 0.08f;
        effect_particle_extra.color[0] = 4.0f;
        effect_particle_extra.color[1] = 4.0f;
        effect_particle_extra.color[2] = 4.0f;
        work_rot[0] = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * wind_spell_three_quarter_pi) +
                            wind_spell_neg_quarter_pi);
        work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) - PI;
        effect_spawn_particle(0x56, 0x20, spell->pos, work_rot, scale.vec, color.vec);
    }

    if ((spell->timer & 1U) == 0) {
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 144.0f;
        effect_particle_extra.color[2] = 96.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f) + 8.0f;
        color.vec[0] = 96.0f;
        color.vec[1] = 108.0f;
        color.vec[2] = 32.0f;
        Vector_Copy(work_pos, spell->pos);
        work_rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        work_rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        radius = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f) + 32.0f;
        scale.vec[2] = radius;
        horiz_radius = radius * cosf(work_rot[0]);
        work_pos[0] -= horiz_radius * sinf(work_rot[1]);
        work_pos[1] -= radius * sinf(work_rot[0]);
        work_pos[2] -= horiz_radius * cosf(work_rot[1]);
        effect_particle_params.life = (rand() % 5) + 0xF;
        effect_spawn_particle(1, 0x10, work_pos, work_rot, scale.vec, color.vec);
    }
}

void ui_cyclone_fly_update(UiWindSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiWindSpellVec4 scale;
    UiWindSpellVec4 color;
    f32 jitter_offset;
    s32 hit_flags;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit_flags = effect_check_spell_hit(spell, 2, 1.0f);
    switch (hit_flags) {
        case 0x1:
        case 0x100:
        case 0x200:
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
            spell->timer = 0x1F;
            spell->state = 1;
            spell->active_flag = 0;
            return;
        case 0x0:
            effect_particle_params.life = 1;
            effect_particle_params.fade = 0;
            effect_particle_params.ctrl = 0;
            scale.vec[0] = 3.0f;
            scale.vec[1] = 3.0f;
            scale.vec[2] = 3.0f;
            color.vec[0] = 0.0f;
            color.vec[1] = 192.0f;
            color.vec[2] = 192.0f;
            effect_spawn_particle(0x22, 0x14, spell->pos, spell->rot, scale.vec, color.vec);

            effect_particle_params.life = 0xF;
            effect_particle_params.fade = 4;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.param_00 = 0.12f;
            effect_particle_extra.param_04 = 0.02f;
            effect_particle_extra.param_08 = (((f32)(game_frame_counter & 0x3F) * 0.015625f) * TWO_PI) - PI;
            jitter_offset = wind_spell_jitter_table[(u8)game_frame_counter] * 0.7f;
            work_rot[0] = (-spell->rot[0] + 0.35f) - jitter_offset;
            work_rot[1] = ((spell->rot[1] + PI) + 0.35f) - jitter_offset;
            work_rot[2] = 0.1f;
            work_rot[3] = 1.0f;
            scale.vec[0] = 1.5f;
            scale.vec[1] = 0.2f;
            effect_particle_extra.color[0] = 16.0f;
            effect_particle_extra.color[1] = 48.0f;
            effect_particle_extra.color[2] = 192.0f;
            color.vec[0] = 32.0f;
            color.vec[1] = 64.0f;
            color.vec[2] = 224.0f;
            color.vec[3] = 128.0f;
            effect_spawn_particle(4, 0x14, spell->pos, work_rot, scale.vec, color.vec);
            break;
        default:
            break;
    }
}
