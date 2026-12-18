/* Palette ring flash bursts, charge orb lifecycle, and radial lightning bolt burst emitters. */
#include "common.h"
#include "effect/effect_charge_orb_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_palette_ring_burst_a_update(EffectChargeOrbSpell *spell) {
    EffectChargeOrbVec4 work_scale;
    EffectChargeOrbVec4 work_color;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer == 5U) {
        effect_particle_params.life = 0x28;
        effect_particle_params.fade = 0xF;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.02617994f;
        menu_spell_get_palette_color(effect_particle_extra.color, spell->palette_index, 1.0f);
        work_scale.vec[0] = 0.15f;
        work_scale.vec[1] = 0.6f;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 0.0f;
        work_color.vec[2] = 0.0f;
        effect_spawn_particle(0x19, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);

        effect_particle_params.life = 0x19;
        effect_particle_params.fade = 0xF;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 64.0f;
        effect_particle_extra.color[1] = 64.0f;
        effect_particle_extra.color[2] = 64.0f;
        work_scale.vec[0] = 2.0f;
        work_scale.vec[1] = 0.0f;
        work_color.vec[0] = 128.0f;
        work_color.vec[1] = 128.0f;
        work_color.vec[2] = 128.0f;
        effect_spawn_particle(0x17, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    }

    if (spell->timer == 1U) {
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 48.0f;
        effect_particle_extra.color[1] = 48.0f;
        effect_particle_extra.color[2] = 48.0f;
        work_scale.vec[0] = 2.0f;
        work_scale.vec[1] = 0.0f;
        work_color.vec[0] = 128.0f;
        work_color.vec[1] = 128.0f;
        work_color.vec[2] = 128.0f;
        effect_spawn_particle(0x17, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    }
}

void effect_palette_ring_burst_b_update(EffectChargeOrbSpell *spell) {
    EffectChargeOrbVec4 work_scale;
    EffectChargeOrbVec4 work_color;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer == 5U) {
        effect_particle_params.life = 0x1C;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.02617994f;
        menu_spell_get_palette_color(effect_particle_extra.color, spell->palette_index, 1.0f);
        work_scale.vec[0] = 0.5f;
        work_scale.vec[1] = 0.35f;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 0.0f;
        work_color.vec[2] = 0.0f;
        effect_spawn_particle(0x19, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);

        effect_particle_params.life = 0xF;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 64.0f;
        effect_particle_extra.color[1] = 64.0f;
        effect_particle_extra.color[2] = 64.0f;
        work_scale.vec[0] = 2.0f;
        work_scale.vec[1] = 0.0f;
        work_color.vec[0] = 128.0f;
        work_color.vec[1] = 128.0f;
        work_color.vec[2] = 128.0f;
        effect_spawn_particle(0x17, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    }

    if (spell->timer == 1U) {
        effect_particle_params.life = 0xF;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 16.0f;
        effect_particle_extra.color[1] = 16.0f;
        effect_particle_extra.color[2] = 96.0f;
        work_scale.vec[0] = 2.0f;
        work_scale.vec[1] = 0.0f;
        work_color.vec[0] = 64.0f;
        work_color.vec[1] = 64.0f;
        work_color.vec[2] = 128.0f;
        effect_spawn_particle(0x17, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    }
}

void effect_palette_pulse_burst_update(EffectChargeOrbSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectChargeOrbVec4 work_scale;
    EffectChargeOrbVec4 work_color;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if ((spell->timer >= 0x10U) && ((spell->timer & 3U) == 0U)) {
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        work_scale.vec[0] = 2.0f;
        work_scale.vec[1] = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, spell->palette_index, 0.75f);
        menu_spell_get_palette_color(work_color.vec, spell->palette_index, 0.0f);
        work_color.vec[3] = 128.0f;
        work_vel[0] = 0.0f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;
        work_vel[3] = 1.0f;
        effect_spawn_particle(0x17, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    if (spell->timer == 0x14U) {
        effect_particle_params.life = (s32)spell->timer;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 64.0f;
        effect_particle_extra.color[1] = 64.0f;
        effect_particle_extra.color[2] = 64.0f;
        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 2.0f;
        work_color.vec[0] = 32.0f;
        work_color.vec[1] = 32.0f;
        work_color.vec[2] = 32.0f;
        work_color.vec[3] = 128.0f;
        effect_spawn_particle(0x17, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }
}

void effect_charge_orb_init(EffectChargeOrbSpell *spell) {
    spell->timer = 0xC8U;
    spell->move_speed = 25.0f;
    spell->vel_y = 0.0f;
    spell->scale = 1.0f;
    spell->charge_progress = 0.1f;
    spell->active_flag = 1;
}

void effect_charge_orb_update(EffectChargeOrbSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectChargeOrbVec4 work_scale;
    EffectChargeOrbVec4 work_color;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->charge_progress <= 0.0f) {
        spell->timer = 1U;
        return;
    }

    if (spell->charge_progress >= 1.0f) {
        if (spell->timer == 0xC8U) {
            ring_act_set_xy_velocity(spell);
        }
        ring_calc_orb_pulse_scale(spell, work_scale.vec);
        if (ring_step_gravity_projectile_hit(spell) != 0) {
            return;
        }
    } else {
        if (ring_update_twin_bone_arc(spell) != 0) {
            return;
        }
        work_scale.vec[0] = spell->charge_progress;
        work_scale.vec[1] = spell->charge_progress;
        work_scale.vec[2] = spell->charge_progress;
        if ((game_frame_counter % 6U) == 0U) {
            sound_ops_a_play_se_3d(0x20A, 0x480040, spell->pos, 2560.0f);
        }
    }

    work_vel[0] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
    work_vel[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
    work_vel[2] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
    menu_spell_get_palette_color(work_color.vec, 7, 1.0f);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    work_color.vec[3] = 48.0f;
    effect_spawn_particle(0x1E, 0xA, spell->pos, work_vel, work_scale.vec, work_color.vec);

    work_scale.vec[0] *= 1.75f;
    work_scale.vec[1] *= 1.75f;
    work_scale.vec[2] *= 1.75f;
    menu_spell_get_palette_color(work_color.vec, 7, 1.0f);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    work_color.vec[3] = 160.0f;
    effect_spawn_particle(0x20, 9, spell->pos, work_vel, work_scale.vec, work_color.vec);
}

void effect_charge_bolt_burst_update(EffectChargeOrbSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 arc_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectChargeOrbVec4 work_scale;
    EffectChargeOrbVec4 work_color;
    f32 angle;
    f32 dist;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);

    if ((game_frame_counter % 6U) == 0U) {
        sound_ops_a_play_se_3d(0x20A, (s32)(((0x6EU - spell->timer) << 16) | 0x40U), spell->pos, 2560.0f);
    }

    if (spell->timer == 0x3CU) {
        effect_particle_params.life = 0xA;
        effect_particle_params.fade = 6;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_10 = 0.0f;
        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 10.0f;
        Vector_Copy(work_pos, spell->pos);
        work_pos[1] -= 16.0f;
        work_vel[0] = 1.5707963705062866f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 7, 1.0f);
        menu_spell_get_palette_color(work_color.vec, 7, 0.0f);
        effect_spawn_particle(0x22, 0x12, work_pos, work_vel, work_scale.vec, work_color.vec);

        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 4.0f;
        work_vel[0] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        work_vel[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        work_vel[2] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        effect_spawn_particle(0x1E, 0x12, work_pos, work_vel, work_scale.vec, work_color.vec);

        angle = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        for (i = 0; i < 8; i++) {
            angle += 0.7853982f;
            if (angle > 3.1415927410125732f) {
                angle -= 6.2831854820251465f;
            }
            arc_pos[0] = work_pos[0] - (sinf(angle) * 250.0f);
            arc_pos[1] = work_pos[1];
            arc_pos[2] = work_pos[2] - (cosf(angle) * 250.0f);
            dist = Vec_Distance3D(work_pos, arc_pos);
            effect_particle_extra.param_00 = dist;
            if (dist < 50.0f) {
                break;
            }
            effect_particle_extra.param_04 = arc_pos[0];
            effect_particle_extra.param_08 = arc_pos[1];
            effect_particle_extra.param_0C = arc_pos[2];
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_params.life = 4;
            effect_particle_params.fade = 0;
            effect_particle_params.param_08 = 1;
            effect_particle_params.param_10 = 3;
            effect_particle_params.param_14 = 0x5A;
            effect_particle_params.param_18 = 0;
            effect_particle_params.ctrl.bytes[3] = 0;
            work_scale.vec[0] = 1.0f;
            work_scale.vec[1] = 1.0f;
            work_scale.vec[2] = 0.5f;
            menu_spell_get_palette_color(work_color.vec, 7, 1.0f);
            effect_spawn_particle(0xB, 0x2B, work_pos, spell->rot, work_scale.vec, work_color.vec);
        }
    }
}
