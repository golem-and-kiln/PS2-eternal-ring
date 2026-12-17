/* Meteor, spark burst, falling orb, and pillar spell update handlers and particle emitters. */
#include "common.h"
#include "ui/ui_meteor_pillar_spells.h"
#include <stdlib.h>

void ui_meteor_spell_update(UiMeteorPillarSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiMeteorPillarVec4 scale;
    UiMeteorPillarVec4 color;
    f32 next_scale;

    scale = wind_spell_unit_vec;
    color = effect_color_127_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    ui_panel_d_advance_pos(spell);
    effect_check_spell_hit(spell, 2, 1.0f);

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;

    next_scale = spell->scale + 0.2f;
    spell->scale = next_scale;
    scale.vec[0] = next_scale;
    scale.vec[1] = next_scale;
    scale.vec[2] = next_scale;
    work_rot[2] = PI - (((f32)(spell->timer % 20U) / 20.0f) * TWO_PI);
    effect_spawn_particle(4, 9, spell->pos, work_rot, scale.vec, color.vec);

    if (spell->timer >= 0x78U) {
        effect_particle_params.life = 0x3C;
        effect_particle_extra.param_00 = 6.0f;
        effect_particle_extra.param_10 = 0.04f;
        effect_particle_params.ctrl.raw = 0;
        effect_particle_params.fade = 0;
        scale.vec[0] = 3.0f;
        scale.vec[1] = 3.0f;
        scale.vec[2] = 3.0f;
        Vector_Copy(work_rot, spell->rot);
        color.vec[0] = 96.0f;
        color.vec[1] = 96.0f;
        color.vec[2] = 96.0f;
        color.vec[3] = 48.0f;
        work_rot[2] = PI - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI);
        effect_spawn_particle(5, 0x27, spell->pos, work_rot, scale.vec, color.vec);
    }
}

void ui_spark_burst_spell_update(UiMeteorPillarSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiMeteorPillarVec4 scale;
    UiMeteorPillarVec4 color;
    u32 prev_timer;
    s32 count;

    rand();
    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (spell->timer >= 0x2EU) {
        effect_check_spell_hit(spell, 4, 1.0f);
    } else {
        effect_check_spell_hit(spell, 4, 0.0f);
    }

    prev_timer = spell->timer;
    if (prev_timer == 0x5AU) {
        sound_ops_a_play_se_3d(0x1778, 0x3C007F, spell->pos, 2560.0f);
        if (spell->timer == prev_timer) {
            effect_particle_params.life = 0x1C;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl.raw = 0;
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
                work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) + (-PI);
                work_rot[2] = 0.0f;
                effect_spawn_particle(0x29, 0x12, spell->pos, work_rot, scale.vec, color.vec);
            }
        }
    }

    if (spell->timer >= 0x1FU) {
        effect_particle_params.life = 0x40;
        effect_particle_params.fade = 0x18;
        effect_particle_params.param_08 = 0;
        effect_particle_params.param_0C = 0xF423F;
        effect_particle_params.ctrl.raw = 0;
        effect_particle_extra.param_10 = 0.08f;
        effect_particle_extra.color[0] = 4.0f;
        effect_particle_extra.color[1] = 4.0f;
        effect_particle_extra.color[2] = 4.0f;
        scale.vec[0] = 4.0f;
        scale.vec[1] = 4.0f;
        scale.vec[2] = 4.0f;
        color.vec[0] = 192.0f;
        color.vec[1] = 192.0f;
        color.vec[2] = 192.0f;
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.0f) + 4.0f;
        work_rot[0] = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * wind_spell_three_quarter_pi) +
                            wind_spell_neg_quarter_pi);
        work_rot[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI) + (-PI);
        effect_spawn_particle(0x22, 0x20, spell->pos, work_rot, scale.vec, color.vec);
    }

    if (((spell->timer < 0x2DU) || ((game_frame_counter & 3U) != 0U)) && ((spell->timer & 7U) != 0U)) {
        ui_spawn_spell_spark_scatter(spell);
    } else {
        ui_spawn_spell_palette_scatter(spell);
    }
}

void ui_falling_orb_spell_init(UiMeteorPillarSpell *spell) {
    spell->scale = 0.16f;
    spell->active_flag = 1;
    spell->base_scale = 1.0f;
    spell->timer = 0x78U;
    spell->vel_y = 0.0f;
}

void ui_falling_orb_spell_update(UiMeteorPillarSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiMeteorPillarVec4 scale;
    UiMeteorPillarVec4 color;
    f32 life_f;
    s32 count;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 2, 1.0f);
    effect_spell_gravity_move_funcs[0](spell);

    if (spell->timer == 0x78U) {
        effect_particle_extra.param_00 = 0.75f;
        effect_particle_params.life = (s32)spell->timer;
        effect_particle_params.fade = 0x10;
        effect_particle_params.param_08 = (s32)(spell->scale * 1000.0f);
        effect_particle_params.ctrl.raw = 0;
        effect_particle_extra.param_10 = -0.03f;
        scale.vec[0] = spell->base_scale;
        scale.vec[1] = spell->base_scale;
        scale.vec[2] = spell->base_scale;
        menu_spell_get_palette_color(color.vec, 0xA, 0.4f);

        life_f = (f32)effect_particle_params.life;
        effect_particle_extra.color[0] = color.vec[0] / life_f;
        effect_particle_extra.color[1] = color.vec[1] / life_f;
        effect_particle_extra.color[2] = color.vec[2] / life_f;

        for (count = 3; count >= 0; count--) {
            work_rot[0] = 0.7853982f;
            work_rot[1] = PI - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI);
            work_rot[2] = 0.0f;
            effect_spawn_particle(0xC, 0x37, spell->pos, work_rot, scale.vec, color.vec);
        }
    }
}

void ui_pillar_spell_drop_update(UiMeteorPillarSpell *spell) {
    f32 ground_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiMeteorPillarVec4 work_rot;
    UiMeteorPillarVec4 scale;
    UiMeteorPillarVec4 color;

    work_rot = pillar_spell_down_rot_vec4;
    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    Vector_Copy(ground_pos, spell->pos);
    if (ui_menu_effect_is_above_ground(spell, ground_pos) != 0) {
        spell->active = 0;
        return;
    }

    sound_ops_a_play_se_3d(0x1FC, 0x3C0048, spell->pos, 2560.0f);
    effect_particle_extra.param_00 = Vec_Distance3D(spell->pos, ground_pos);
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bytes[3] |= 0x81U;
    effect_particle_extra.param_04 = spell->pos[0];
    effect_particle_extra.param_08 = spell->pos[1];
    effect_particle_extra.param_0C = spell->pos[2];
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.param_08 = 2;
    effect_particle_params.param_10 = 1;
    effect_particle_params.param_14 = 0x4B;
    effect_particle_params.param_18 = 0;
    scale.vec[0] = 3.0f;
    scale.vec[1] = 3.0f;
    scale.vec[2] = 2.5f;
    menu_spell_get_palette_color(color.vec, 8, 1.0f);
    effect_spawn_particle(0xB, 0x32, ground_pos, work_rot.vec, scale.vec, color.vec);

    spell->timer = 2U;
    spell->state = 1;
    spell->pos[1] -= 125.0f;
}

void ui_pillar_spell_burst_update(UiMeteorPillarSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiMeteorPillarVec4 scale;
    UiMeteorPillarVec4 color;
    s32 i;
    s32 count;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (effect_check_spell_hit(spell, 2, 1.0f) == 0x100) {
        spell->timer = 1U;
        return;
    }

    sound_ops_a_play_se_3d(0x1FD, 0x3C0048, spell->pos, 2560.0f);
    effect_particle_params.life = 0x10;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 8, 0.5f);
    menu_spell_get_palette_color(color.vec, 8, 1.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 10.0f;

    for (i = 0; i < 4; i++) {
        work_rot[0] = 0.0f;
        work_rot[1] = (f32)i * PI * 0.25f;
        work_rot[2] = 0.0f;
        effect_spawn_particle(0x17, 0x12, spell->pos, work_rot, scale.vec, color.vec);
    }

    for (i = 0; i < 4; i++) {
        if (i != 2) {
            work_rot[0] = (f32)i * PI * 0.25f;
            work_rot[1] = 0.0f;
            work_rot[2] = 0.0f;
            effect_spawn_particle(0x17, 0x12, spell->pos, work_rot, scale.vec, color.vec);
        }
    }

    for (i = 1; i < 4; i++) {
        if (i != 2) {
            work_rot[0] = (f32)i * PI * 0.25f;
            work_rot[1] = HALF_PI;
            work_rot[2] = 0.0f;
            effect_spawn_particle(0x17, 0x12, spell->pos, work_rot, scale.vec, color.vec);
        }
    }

    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0x37;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 8, 0.5f);
    menu_spell_get_palette_color(color.vec, 8, 1.5f);
    work_rot[0] = 0.0f;
    work_rot[1] = 0.0f;
    work_rot[2] = 0.0f;
    scale.vec[0] = 10.0f;
    scale.vec[1] = 10.0f;
    effect_spawn_particle(0x22, 0x10, spell->pos, work_rot, scale.vec, color.vec);

    effect_particle_params.life = 0x18;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl.raw = 0;
    scale.vec[0] = 1.0f;
    for (count = 0x1F; count >= 0; count--) {
        effect_particle_extra.param_04 = 0.2f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.0f) + 6.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        work_rot[0] = HALF_PI - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * PI);
        work_rot[1] = PI - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI);
        work_rot[2] = 0.0f;
        scale.vec[1] = (2.0f * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))) + 1.0f;
        effect_spawn_particle(2, 0x14, spell->pos, work_rot, scale.vec, color.vec);
    }
}
