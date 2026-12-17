/* Vortex burst emitters, arcing ballistic projectile flight/impact, and delayed sub-spell charge handlers. */
#include "common.h"
#include "effect/effect_arc_and_burst_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_vortex_burst_spell_update(EffectArcBurstSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectArcBurstVec4 work_scale;
    EffectArcBurstVec4 work_color;
    f32 scale_yz;
    f32 angle_y;
    s32 life_offset;
    s32 variant;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer == 0x60U) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F6, 0x300040, spell->pos, 2560.0f);
        effect_w29_b_set_spell_faction(spell, 0);
    }

    if ((game_frame_counter & 1U) == 0U) {
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 160.0f;
        effect_particle_extra.color[1] = 160.0f;
        effect_particle_extra.color[2] = 160.0f;
        Vector_Copy(work_pos, spell->pos);
        work_pos[0] = spell->pos[0] + (64.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 128.0f));
        work_pos[1] = spell->pos[1] - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 120.0f);
        work_pos[2] = spell->pos[2] + (64.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 128.0f));
        work_scale.vec[0] = 0.0f;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 0.0f;
        work_color.vec[2] = 0.0f;
        scale_yz = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) / 1.5f) + 0.1f;
        work_scale.vec[1] = scale_yz;
        work_scale.vec[2] = scale_yz;
        effect_spawn_particle(0x21, 0x10, work_pos, work_vel, work_scale.vec, work_color.vec);
    }

    if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        sound_ops_a_play_se_3d(0x1F8, 0x3C006C, spell->pos, 2560.0f);

        for (i = 0; i < 6; i++) {
            life_offset = rand() % 32;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_10 = 0.0f;
            work_scale.vec[0] = 0.0f;
            effect_particle_params.life = life_offset + 0x30;
            effect_particle_params.fade = life_offset + 0x2C;
            work_scale.vec[1] = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.0) + 6.0);
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= 96.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 192.0f);
            work_pos[1] = (f32)((f64)work_pos[1] - ((f64)(((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 96.0f) + 64.0));
            work_pos[2] -= 96.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 192.0f);
            menu_spell_get_palette_color(work_color.vec, 4, 0.0f);
            menu_spell_get_palette_color(effect_particle_extra.color, 4,
                                         (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.5f) + 0.5f);
            work_vel[0] = 0.0f;
            work_vel[1] = 0.0f;
            work_vel[2] = 0.0f;
            effect_spawn_particle(0xC, 0x10, work_pos, work_vel, work_scale.vec, work_color.vec);
        }
    }

    if ((spell->timer >= 0x61U) && ((game_frame_counter & 7U) == 0U)) {
        for (i = 6; i >= 0; i -= 2) {
            effect_particle_params.life = 0x3C;
            effect_particle_params.fade = 0xF;
            effect_particle_params.param_08 = (s32)spell->timer;
            effect_particle_params.param_0C = (s32)spell->pos[1];
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 12.0f) + 8.0f;
            effect_particle_extra.param_10 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.5f) + 0.5f;
            work_vel[0] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.7853982f) + 0.19634954631328583f;
            angle_y = (spell->rot[1] - 0.7853982f) + (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.5707963705062866f);
            if (angle_y > 3.1415927410125732f) {
                angle_y -= 6.2831854820251465f;
            } else if (angle_y < -3.1415927410125732f) {
                angle_y += 6.2831854820251465f;
            }
            work_vel[1] = angle_y;
            work_pos[0] = spell->pos[0] + (32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f));
            work_pos[1] = spell->pos[1];
            work_pos[2] = spell->pos[2] + (32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f));
            variant = rand() % 2;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_params.ctrl.bytes[3] = 1;
            work_scale.vec[0] = 0.0f;
            work_scale.vec[1] = 0.0f;
            work_scale.vec[2] = 0.0f;
            work_color.vec[0] = 64.0f;
            work_color.vec[1] = 64.0f;
            work_color.vec[2] = 64.0f;
            effect_particle_extra.color[0] = 128.0f;
            effect_particle_extra.color[1] = 128.0f;
            effect_particle_extra.color[2] = 128.0f;
            effect_spawn_particle(variant + 0x27, 0x1B, work_pos, work_vel, work_scale.vec, work_color.vec);
        }
    }
}

void effect_arc_spell_fly_update(EffectArcBurstSpell *spell) {
    EffectArcBurstVec4 work_scale;
    EffectArcBurstVec4 work_color;
    s32 move_result;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer == 0x12CU) {
        effect_arc_spell_calc_launch(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    move_result = effect_spell_gravity_move_funcs[0](spell);
    if (move_result == 1) {
        spell->timer = 1U;
        return;
    }
    if (move_result == 2) {
        spell->timer = 2U;
        spell->state = 2;
        return;
    }

    if (effect_check_spell_hit(spell, 2, 1.0f) != 0) {
        spell->state = 1;
        sound_ops_a_play_se_3d(0x1771, 0x3C007F, spell->pos, 2560.0f);
        spell->timer = 2U;
        return;
    }

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_params.ctrl.bytes[2] |= 0x10U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_spawn_particle(0x33, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);
}

void effect_arc_spell_impact_update(EffectArcBurstSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectArcBurstVec4 work_scale;
    EffectArcBurstVec4 work_color;
    f32 floor_y;
    f32 angle;
    f32 scale_val;
    s32 table_idx;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_slate_128_vec4;

    effect_particle_extra.param_00 = 1.0f;
    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = -0.01666666753590107f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.color[0] = 52.0f;
    effect_particle_extra.color[1] = 53.0f;
    effect_particle_extra.color[2] = 59.0f;
    work_vel[3] = 1.0f;
    work_scale.vec[0] = 3.0f;
    work_scale.vec[1] = 6.0f;
    work_color.vec[0] = 52.0f;
    work_color.vec[1] = 53.0f;
    work_color.vec[2] = 59.0f;

    for (i = 0; i < 12; i++) {
        work_vel[0] = 0.3926991f;
        work_vel[2] = 0.0f;
        angle = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
        work_vel[1] = angle;
        table_idx = (s32)((angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        Vector_Copy(work_pos, spell->pos);
        work_pos[0] -= sin_cos_table[table_idx] * 32.0f;
        work_pos[2] -= sin_cos_table[table_idx + 0x400] * 32.0f;
        effect_spawn_particle(0xC, 0x14, work_pos, work_vel, work_scale.vec, work_color.vec);
    }

    effect_particle_params.life = 0x30;
    effect_particle_params.fade = 0x10;
    effect_particle_params.param_08 = 0;
    effect_particle_params.ctrl.raw = 0U;
    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.param_0C = (s32)floor_y;
    } else {
        effect_particle_params.param_0C = 0xF423F;
    }

    for (i = 0; i < 16; i++) {
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.0f) + 3.0f;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 2.5f;
        effect_particle_extra.color[1] = 2.5f;
        effect_particle_extra.color[2] = 2.5f;
        Vector_Copy(work_vel, spell->rot);
        work_vel[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.5707963705062866f;
        angle = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        if (angle > 3.1415927410125732f) {
            angle -= 6.2831854820251465f;
        } else if (angle < -3.1415927410125732f) {
            angle += 6.2831854820251465f;
        }
        work_vel[1] = angle;
        scale_val = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.5) + 0.5);
        work_scale.vec[0] = scale_val;
        work_scale.vec[1] = scale_val;
        work_scale.vec[2] = scale_val;
        work_color.vec[0] = 128.0f;
        work_color.vec[1] = 128.0f;
        work_color.vec[2] = 128.0f;
        effect_spawn_particle(0x5D, 0x20, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }
}

void effect_arc_spell_calc_launch(EffectArcBurstSpell *spell) {
    f32 dist_xz;
    f32 speed;
    f32 dist_ratio;
    f32 launch_angle;

    dist_xz = Vec_DistanceXZ(effect_camera_spawn_pos, spell->pos);
    speed = spell->move_speed;
    dist_ratio = ((f32)((f64)dist_xz * 0.75) * 0.294f) / (speed * speed);
    if (dist_ratio > 1.0f) {
        launch_angle = 0.7853982f;
    } else {
        launch_angle = asinf(dist_ratio) * 0.5f;
    }
    spell->vel_y = -spell->move_speed * sinf(launch_angle);
    spell->move_speed *= cosf(launch_angle);
}

void effect_delayed_subspell_charge_update(EffectArcBurstSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }
    if (spell->timer < 2U) {
        spell->timer = 0x169U;
        spell->state = 1;
    }
}
