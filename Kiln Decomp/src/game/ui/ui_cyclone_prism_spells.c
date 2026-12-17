/* Cyclone impact, ring burst, and prism bolt spell state handlers and particle emitters. */
#include "common.h"
#include "ui/ui_cyclone_prism_spells.h"
#include <math.h>
#include <stdlib.h>

void ui_cyclone_impact_update(UiCyclonePrismSpell *spell) {
    f32 work_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiCyclonePrismVec4 scale;
    UiCyclonePrismVec4 color;
    f32 radius;
    f32 horiz_radius;
    s32 count;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    if (spell->timer != 0x1EU) {
        return;
    }

    for (count = 0x17; count >= 0; count--) {
        effect_particle_extra.param_00 = 4.0f;
        effect_particle_params.life = 0x40;
        effect_particle_params.param_08 = 0;
        effect_particle_params.fade = 0x20;
        effect_particle_params.param_0C = 0xF423F;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_10 = 0.02f;
        effect_particle_extra.color[2] = 4.0f;
        effect_particle_extra.color[1] = 4.0f;
        effect_particle_extra.color[0] = 4.0f;
        work_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) - PI;
        work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) - PI;
        scale.vec[0] = 1.0f;
        scale.vec[1] = 1.0f;
        scale.vec[2] = 1.0f;
        color.vec[0] = 16.0f;
        color.vec[1] = 64.0f;
        color.vec[2] = 224.0f;
        effect_spawn_particle(0x22, 0x20, spell->pos, work_rot, scale.vec, color.vec);
    }

    for (count = 3; count >= 0; count--) {
        Vector_Copy(work_pos, spell->pos);
        work_rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        work_rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        radius = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 20.0f;
        horiz_radius = radius * cosf(work_rot[0]);
        work_pos[0] -= horiz_radius * sinf(work_rot[1]);
        work_pos[1] -= radius * sinf(work_rot[0]);
        work_pos[2] -= horiz_radius * cosf(work_rot[1]);
        scale.vec[0] = 0.0f;
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f) + 1.0f;
        scale.vec[2] = 1.0f;
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 16.0f;
        effect_particle_extra.color[1] = 48.0f;
        effect_particle_extra.color[2] = 192.0f;
        color.vec[0] = 32.0f;
        color.vec[1] = 64.0f;
        color.vec[2] = 224.0f;
        work_rot[0] = 0.0f;
        work_rot[1] = 0.0f;
        work_rot[2] = 0.0f;
        effect_spawn_particle(1, 0x10, work_pos, work_rot, scale.vec, color.vec);
    }
}

void ui_ring_burst_charge_update(UiCyclonePrismSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiCyclonePrismVec4 scale;
    UiCyclonePrismVec4 color;
    s32 i;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    effect_particle_extra.param_00 = 2.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[1] = 128.0f;
    effect_particle_extra.color[2] = 48.0f;
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 1.0f;
    scale.vec[2] = 1.0f;
    scale.vec[3] = 1.0f;
    color.vec[0] = 64.0f;
    color.vec[1] = 64.0f;
    color.vec[2] = 24.0f;
    work_rot[0] = 0.0f;
    work_rot[1] = 0.0f;

    for (i = 0; i < 0x10; i++) {
        work_rot[2] = ((f32)i * TWO_PI) * 0.0625f;
        effect_spawn_particle(0xC, 0xC, spell->pos, work_rot, scale.vec, color.vec);
    }

    sound_ops_a_play_se_3d(0x1FB, 0x3C006C, spell->pos, 2560.0f);
    spell->timer = 0xC9;
    spell->state = 1;
}

void ui_ring_burst_fly_update(UiCyclonePrismSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiCyclonePrismVec4 scale;
    UiCyclonePrismVec4 color;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if ((effect_check_spell_hit(spell, 2, 1.0f) != 0) || (spell->timer == 1U)) {
        spell->state = 2;
        spell->timer = 0x3D;
        sound_ops_a_play_se_3d(0x200, 0x430050, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x430050, spell->pos, 2560.0f);
        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    work_rot[0] = PI - (((f32)(game_frame_counter & 0x3FU) * TWO_PI) * 0.015625f);
    work_rot[1] = 0.0f;
    work_rot[2] = 0.0f;
    menu_spell_get_palette_color(color.vec, 8, 0.05f);
    effect_spawn_particle(0x8B, 0xA, spell->pos, work_rot, scale.vec, color.vec);

    menu_spell_get_palette_color(color.vec, 8, 1.0f);
    work_rot[2] = PI - (((f32)(game_frame_counter & 0x7FU) * TWO_PI) * 0.0078125f);
    effect_spawn_particle(0xC, 9, spell->pos, work_rot, scale.vec, color.vec);

    work_rot[2] = (((f32)(game_frame_counter & 0x3FU) * TWO_PI) * 0.015625f) - PI;
    effect_spawn_particle(0xC, 9, spell->pos, work_rot, scale.vec, color.vec);
}

void ui_ring_burst_impact_update(UiCyclonePrismSpell *spell) {
    f32 work_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiCyclonePrismVec4 scale;
    UiCyclonePrismVec4 color;
    s32 count;

    scale = wind_spell_triple_scale;
    color = wind_spell_gray_color;
    if ((game_frame_counter % 60U) == 0U) {
        menu_spell_clear_extra(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 4, 0.8f);
    if (spell->timer != 0x3CU) {
        return;
    }

    effect_particle_params.life = (s32)spell->timer;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_10 = 0.0f;
    menu_spell_get_palette_color(color.vec, 8, 0.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 8, 1.0f);

    for (count = 3; count >= 0; count--) {
        Vector_Copy(work_pos, spell->pos);
        work_pos[0] -= 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        work_pos[1] -= 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        work_pos[2] -= 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f) + 4.0f;
        effect_spawn_particle(0xC, 0x10, work_pos, spell->rot, scale.vec, color.vec);
    }

    for (count = 0x17; count >= 0; count--) {
        effect_particle_extra.param_00 = 4.0f;
        effect_particle_params.life = 0x18;
        effect_particle_params.param_08 = 0;
        effect_particle_params.fade = 8;
        effect_particle_params.param_0C = 0xF423F;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_10 = 0.02f;
        work_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) - PI;
        work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) - PI;
        scale.vec[0] = 1.0f;
        scale.vec[1] = 1.0f;
        scale.vec[2] = 1.0f;
        menu_spell_get_palette_color(color.vec, 8, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 8, 0.02f);
        effect_spawn_particle(0xA, 0x20, spell->pos, work_rot, scale.vec, color.vec);
    }
}

void ui_prism_bolt_charge_update(UiCyclonePrismSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(0xC, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1779, 0x3C007F, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0xC9;
        spell->timer = 0xC9;
    }
}

void ui_prism_bolt_fly_update(UiCyclonePrismSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    UiCyclonePrismVec4 scale;
    UiCyclonePrismVec4 color;
    f32 fade_out_scale;
    f32 fade_in_scale;
    f32 double_fade;
    f32 body_scale;
    f32 next_yaw;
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
                    sound_ops_a_play_se_3d(0x177A, 0x3C006C, spell->pos, 4096.0f);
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
    ui_sample_cycle_color(spell, color.vec);
    Vector_Scale(color.vec, color.vec, fade_in_scale * 0.25f);
    effect_spawn_particle(0x8B, 0xA, spell->pos, spell->rot, scale.vec, color.vec);

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    ui_sample_cycle_color(spell, color.vec);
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
    ui_sample_cycle_color(spell, color.vec);
    Vector_Scale(color.vec, color.vec, fade_in_scale);
    effect_particle_extra.color[0] = color.vec[0] * 0.7f;
    effect_particle_extra.color[1] = color.vec[1] * 0.7f;
    effect_particle_extra.color[2] = color.vec[2] * 0.7f;
    effect_spawn_particle(1, 0x10, spell->pos, spell->rot, scale.vec, color.vec);

    effect_particle_params.life = 0x19;
    effect_particle_params.fade = 5;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_10 = 0.024543693f;
    scale.vec[0] = fade_out_scale * 3.0f;
    scale.vec[1] = fade_out_scale;
    scale.vec[2] = 0.0f;
    ui_sample_cycle_color(spell, color.vec);
    Vector_Scale(color.vec, color.vec, fade_in_scale);
    effect_particle_extra.color[0] = color.vec[0] * 0.7f;
    effect_particle_extra.color[1] = color.vec[1] * 0.7f;
    effect_particle_extra.color[2] = color.vec[2] * 0.7f;
    effect_spawn_particle(4, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
}
