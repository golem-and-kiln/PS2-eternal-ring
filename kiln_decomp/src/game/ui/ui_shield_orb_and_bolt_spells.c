/* Shield impact, flame orb, bolt, gravity orb, and ring spark spiral spell update handlers. */
#include "common.h"
#include "ui/ui_shield_orb_and_bolt_spells.h"
#include <math.h>
#include <stdlib.h>

void ui_shield_spell_impact_update(UiShieldOrbBoltSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiShieldOrbBoltVec4 work_scale;
    UiShieldOrbBoltVec4 work_color;
    f32 horiz_radius;
    s32 i;

    work_scale = wind_spell_triple_scale;
    work_color = wind_spell_gray_color;

    if (spell->timer == 0x1EU) {
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.ctrl.bytes[2] |= 4U;
        effect_particle_params.life = 0x18;
        effect_particle_extra.color[2] = 108.0f;
        effect_particle_params.fade = 0x10;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 124.0f;
        work_scale.vec[1] = 8.0f;
        work_color.vec[0] = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        work_scale.vec[0] = 0.0f;
        work_color.vec[2] = 0.0f;
        work_color.vec[1] = 0.0f;

        for (i = 3; i >= 0; i--) {
            work_rot[0] = (f32)((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.1415927410125732f) +
                                wind_spell_neg_half_pi);
            work_rot[2] = 0.0f;
            work_rot[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) +
                          (-3.1415927410125732f);
            effect_spawn_particle(0x29, 0x12, spell->pos, work_rot, work_scale.vec, work_color.vec);
        }
    }

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.ctrl.bytes[2] |= 4U;
    effect_particle_params.life = 0x40;
    effect_particle_params.fade = 0x18;
    effect_particle_params.param_0C = 0xF423F;
    work_color.vec[0] = 128.0f;
    effect_particle_params.param_08 = 0;
    work_scale.vec[2] = 4.0f;
    work_scale.vec[1] = 4.0f;
    work_scale.vec[0] = 4.0f;
    work_color.vec[2] = 128.0f;
    work_color.vec[1] = 128.0f;

    for (i = 1; i >= 0; i--) {
        effect_particle_extra.param_10 = 0.08f;
        effect_particle_extra.color[2] = 4.0f;
        effect_particle_extra.color[1] = 4.0f;
        effect_particle_extra.color[0] = 4.0f;
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.0f) + 4.0f;
        work_rot[0] = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * wind_spell_three_quarter_pi) +
                            wind_spell_neg_quarter_pi);
        work_rot[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
        effect_spawn_particle(2, 0x20, spell->pos, work_rot, work_scale.vec, work_color.vec);
    }

    if ((spell->timer % 3U) == 0U) {
        work_scale.vec[0] = 0.0f;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.ctrl.bytes[2] |= 4U;
        effect_particle_params.fade = 0xA;
        effect_particle_extra.color[0] = 128.0f;
        work_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 18.0f) + 8.0f;
        work_color.vec[1] = 108.0f;
        effect_particle_extra.color[1] = 144.0f;
        effect_particle_extra.color[2] = 96.0f;
        effect_particle_extra.param_10 = 0.0f;
        work_color.vec[0] = 96.0f;
        work_color.vec[2] = 32.0f;
        Vector_Copy(work_pos, spell->pos);

        work_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
        work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
        work_scale.vec[2] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 96.0f) + 32.0f;

        horiz_radius = work_scale.vec[2] * cosf(work_rot[0]);
        work_pos[0] -= horiz_radius * sinf(work_rot[1]);
        work_pos[1] -= work_scale.vec[2] * sinf(work_rot[0]);
        horiz_radius = work_scale.vec[2] * cosf(work_rot[0]);
        work_pos[2] -= horiz_radius * cosf(work_rot[1]);

        effect_particle_params.life = (rand() % 5) + 0xF;
        effect_spawn_particle(1, 0x10, work_pos, work_rot, work_scale.vec, work_color.vec);
    }
}

void ui_flame_orb_spell_update(UiShieldOrbBoltSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiShieldOrbBoltVec4 work_scale;
    UiShieldOrbBoltVec4 work_color;
    f32 next_scale;

    work_scale = wind_spell_unit_vec;
    work_color = effect_color_127_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    ui_panel_a_step_flame_orb(spell);
    effect_check_spell_hit(spell, 2, 1.0f);

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.fade = 0;

    next_scale = spell->scale + 0.1f;
    spell->scale = next_scale;
    work_scale.vec[0] = next_scale;
    work_scale.vec[2] = next_scale;
    work_scale.vec[1] = next_scale;
    work_rot[2] = 3.1415927410125732f - (((f32)(spell->timer % 20U) / 20.0f) * 6.2831854820251465f);
    menu_spell_get_palette_color(work_color.vec, 1, 1.0f);
    effect_spawn_particle(0xC, 9, spell->pos, work_rot, work_scale.vec, work_color.vec);
}

void ui_bolt_spell_update(UiShieldOrbBoltSpell *spell) {
    UiShieldOrbBoltVec4 work_scale;
    UiShieldOrbBoltVec4 work_color;

    work_scale = wind_spell_unit_vec;
    work_color = wind_spell_gray_color;

    effect_w33_c_find_spell_target();
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (effect_check_spell_hit(spell, 2, 1.0f) != 0) {
        sound_ops_a_play_se_3d(0x1772, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 1U;
        return;
    }

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl.bytes[2] |= 0x10U;
    effect_particle_params.fade = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_spawn_particle(0x8D, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.fade = 0;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    menu_spell_get_palette_color(work_color.vec, 2, (sin_cos_table[(spell->timer & 0x3FU) << 6] * 0.2f) + 0.5f);
    effect_spawn_particle(0x9F, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);
}

void ui_gravity_orb_spell_init(UiShieldOrbBoltSpell *spell) {
    spell->scale = 0.16f;
    spell->active_flag = 1;
    spell->base_scale = 1.0f;
    spell->timer = 0x78U;
    spell->vel_y = 0.0f;
}

void ui_gravity_orb_spell_update(UiShieldOrbBoltSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiShieldOrbBoltVec4 work_scale;
    UiShieldOrbBoltVec4 work_color;
    f32 life_f;
    f32 yaw;
    s32 table_idx;
    s32 i;

    work_scale = wind_spell_unit_vec;
    work_color = wind_spell_gray_color;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 2, 1.0f);
    effect_spell_gravity_move_funcs[0](spell);

    if (spell->timer == 0x78U) {
        effect_particle_extra.param_00 = 3.0f;
        effect_particle_params.life = (s32)spell->timer;
        effect_particle_params.fade = 0x10;
        effect_particle_params.param_08 = (s32)(spell->scale * 1000.0f);
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = -0.03f;
        work_scale.vec[0] = spell->base_scale;
        work_scale.vec[2] = spell->base_scale;
        work_scale.vec[1] = spell->base_scale;
        menu_spell_get_palette_color(work_color.vec, 0xA, 0.4f);

        life_f = (f32)effect_particle_params.life;
        effect_particle_extra.color[0] = work_color.vec[0] / life_f;
        effect_particle_extra.color[2] = work_color.vec[2] / life_f;
        effect_particle_extra.color[1] = work_color.vec[1] / life_f;

        work_rot[0] = 0.7853982f;
        work_rot[2] = 0.0f;
        yaw = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        work_rot[1] = yaw;

        for (i = 7; i >= 0; i--) {
            yaw += 0.7853982f;
            if (yaw > 3.1415927410125732f) {
                yaw -= 6.2831854820251465f;
            } else if (yaw < -3.1415927410125732f) {
                yaw += 6.2831854820251465f;
            }
            work_rot[1] = yaw;
            table_idx = (s32)((yaw * 4096.0f) / 6.2831854820251465f) & 0xFFF;
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= sin_cos_table[table_idx] * 40.0f;
            work_pos[2] -= sin_cos_table[table_idx + 0x400] * 40.0f;
            effect_spawn_particle(0xC, 0x37, work_pos, work_rot, work_scale.vec, work_color.vec);
        }
    }
}

void ui_ring_spark_spiral_update(UiShieldOrbBoltSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_scale[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiShieldOrbBoltVec4 work_color;
    f32 spark_scale;
    f32 scale_step;
    s32 i;

    work_color = effect_color_127_64_vec4;

    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 4;
    effect_particle_params.param_0C = 0xF423F;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.param_08 = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.03f);
    menu_spell_get_palette_color(work_color.vec, 4, 1.5f);

    for (i = 0; i < spell->max_timer; i++) {
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 4.0f) + 14.0f;
        work_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.0471975803375244f;
        work_rot[1] = 3.1415927410125732f - (((f32)i * 0.0625f) * 6.2831854820251465f);
        Vector_Copy(work_pos, spell->pos);
        work_pos[0] -= sinf(work_rot[1]) * 50.0f;
        work_pos[2] -= cosf(work_rot[1]) * 50.0f;
        work_color.vec[3] = 96.0f;

        spark_scale = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 4.0f) + 2.0f;
        scale_step = spark_scale * 0.25f;
        work_scale[2] = spark_scale;
        work_scale[1] = spark_scale;
        work_scale[0] = scale_step;
        effect_particle_extra.param_10 = scale_step / (f32)effect_particle_params.life;
        effect_spawn_particle(2, 0x21, work_pos, work_rot, work_scale, work_color.vec);
    }

    effect_w29_b_set_spell_faction(spell, 0);
}
