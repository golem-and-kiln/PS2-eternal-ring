/* Gust spell impact burst and ember storm spell charge, flight, and impact emitters. */
#include "common.h"
#include "effect/effect_gust_and_ember_storm_spells.h"
#include <math.h>
#include <stdlib.h>

static f32 effect_wrap_angle_pi(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

void effect_gust_spell_impact_update(EffectGustStormSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectGustStormVec4 work_scale;
    EffectGustStormVec4 work_color;
    f32 radius;
    f32 horiz_radius;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer != 0x1EU) {
        return;
    }

    effect_w29_b_set_spell_faction(spell, 0);

    for (i = 0; i < 24; i++) {
        effect_particle_extra.param_00 = 4.0f;
        effect_particle_params.life = 0x40;
        effect_particle_params.param_08 = 0;
        effect_particle_params.fade = 0x20;
        effect_particle_params.param_0C = 0xF423F;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.02f;
        effect_particle_extra.color[0] = 4.0f;
        effect_particle_extra.color[1] = 4.0f;
        effect_particle_extra.color[2] = 4.0f;
        work_rot[0] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
        work_rot[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
        work_scale.vec[0] = 1.0f;
        work_scale.vec[1] = 1.0f;
        work_scale.vec[2] = 1.0f;
        work_color.vec[0] = 192.0f;
        work_color.vec[1] = 192.0f;
        work_color.vec[2] = 192.0f;
        effect_spawn_particle(0x22, 0x20, spell->pos, work_rot, work_scale.vec, work_color.vec);
    }

    for (i = 0; i < 4; i++) {
        Vector_Copy(work_pos, spell->pos);
        work_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
        work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
        radius = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 20.0f;
        horiz_radius = radius * cosf(work_rot[0]);
        work_pos[0] -= horiz_radius * sinf(work_rot[1]);
        work_pos[1] -= radius * sinf(work_rot[0]);
        work_pos[2] -= (radius * cosf(work_rot[0])) * cosf(work_rot[1]);

        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 192.0f;
        effect_particle_extra.color[1] = 192.0f;
        effect_particle_extra.color[2] = 192.0f;
        work_rot[0] = 0.0f;
        work_rot[1] = 0.0f;
        work_rot[2] = 0.0f;
        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 4.0f) + 1.0f;
        work_scale.vec[2] = 1.0f;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 0.0f;
        work_color.vec[2] = 0.0f;
        effect_spawn_particle(1, 0x10, work_pos, work_rot, work_scale.vec, work_color.vec);
    }
}

void effect_ember_storm_charge_update(EffectGustStormSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 3;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }
    if (spell->timer < 2U) {
        spell->state = 1;
        spell->max_timer = 0x3D;
        spell->timer = 0x3DU;
        sound_ops_a_play_se_3d(0x1FB, 0x3C006C, spell->pos, 2560.0f);
    }
}

void effect_ember_storm_fly_update(EffectGustStormSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectGustStormVec4 work_scale;
    EffectGustStormVec4 work_color;
    f32 scale_val;
    f32 pitch_angle;
    f32 yaw_angle;
    f32 offset_dist;
    f32 horiz_dist;
    f32 glow_color;
    s32 pitch_idx;
    s32 yaw_idx;
    s32 hit_flags;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (spell->timer >= 0x19U) {
        hit_flags = effect_check_spell_hit(spell, 2, 0.7f);
        switch (hit_flags) {
        case 0x1:
        case 0x200:
            spell->timer = 0x3DU;
            spell->state = 2;
            effect_w29_b_max_actor_mark(spell->target, 0x3C);
            spell->active_flag = 0;
            return;
        case 0x100:
            spell->timer = 2U;
            spell->state = 3;
            spell->active_flag = 0;
            return;
        case 0:
            break;
        default:
            return;
        }
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.fade = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    if (spell->timer < 0x20U) {
        scale_val = (f32)spell->timer * 0.03125f;
        work_scale.vec[0] = scale_val;
        work_scale.vec[1] = scale_val;
        work_scale.vec[2] = scale_val;
    }
    effect_spawn_particle(0x27, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);

    for (i = 0; i < 4; i++) {
        pitch_angle = -((spell->rot[0] + 0.19634954631328583f) -
                        (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.3926991f));
        yaw_angle = ((spell->rot[1] + 0.19634954631328583f) -
                     (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.3926991f)) +
                    3.1415927410125732f;
        offset_dist = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 32.0f) + 80.0f;
        pitch_idx = (s32)((pitch_angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        yaw_idx = (s32)((yaw_angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;

        Vector_Copy(work_pos, spell->pos);
        horiz_dist = offset_dist * sin_cos_table[pitch_idx + 0x400];
        work_pos[0] -= horiz_dist * sin_cos_table[yaw_idx];
        work_pos[1] -= offset_dist * sin_cos_table[pitch_idx];
        work_pos[2] -= horiz_dist * sin_cos_table[yaw_idx + 0x400];

        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        if (spell->timer < 0x20U) {
            scale_val = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.16f) * ((f32)spell->timer * 0.03125f);
        } else {
            scale_val = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.16f;
        }
        work_scale.vec[0] = scale_val;
        work_scale.vec[1] = scale_val;
        work_scale.vec[2] = scale_val;
        effect_spawn_particle(0x11, 0xA, work_pos, spell->rot, work_scale.vec, work_color.vec);
    }

    if ((game_frame_counter & 1U) == 0U) {
        effect_particle_params.life = 0x20;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl.raw = 0U;
        work_color.vec[0] = 16.0f;
        work_color.vec[1] = 16.0f;
        work_color.vec[2] = 16.0f;
        work_scale.vec[0] = 3.0f;
        glow_color = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 16.0f) + 32.0f;
        effect_particle_extra.color[0] = glow_color;
        effect_particle_extra.color[1] = glow_color;
        effect_particle_extra.color[2] = glow_color;
        work_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 4.0f) + 4.0f;

        pitch_angle = -((spell->rot[0] + 0.3926991f) -
                        (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.7853982f));
        yaw_angle = ((spell->rot[1] + 0.3926991f) -
                     (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.7853982f)) +
                    3.1415927410125732f;
        pitch_idx = (s32)((pitch_angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        yaw_idx = (s32)((yaw_angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;

        Vector_Copy(work_pos, spell->pos);
        horiz_dist = sin_cos_table[pitch_idx + 0x400] * 48.0f;
        work_pos[0] += horiz_dist * sin_cos_table[yaw_idx];
        work_pos[1] += sin_cos_table[pitch_idx] * 48.0f;
        work_pos[2] += horiz_dist * sin_cos_table[yaw_idx + 0x400];
        effect_spawn_particle(0xC, 0x10, work_pos, spell->rot, work_scale.vec, work_color.vec);
    }
}

void effect_ember_storm_impact_update(EffectGustStormSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectGustStormVec4 work_scale;
    EffectGustStormVec4 work_color;
    f32 floor_y;
    f32 scale_val;
    f32 scale_yz;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    work_scale.vec[0] = 1.0f;
    work_scale.vec[1] = 1.0f;
    work_scale.vec[2] = 1.0f;
    work_color.vec[0] = 128.0f;
    work_color.vec[1] = 128.0f;
    work_color.vec[2] = 128.0f;
    effect_spawn_particle(0x27, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);

    if (spell->timer == 0x3CU) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F6, 0x640040, spell->pos, 2560.0f);
        effect_w29_b_set_spell_faction(spell, 0);

        for (i = 0; i < 16; i++) {
            effect_particle_params.life = 0x30;
            effect_particle_params.param_0C = 0xF423F;
            effect_particle_params.fade = 0x10;
            effect_particle_params.param_08 = 0;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_10 = 0.02f;
            effect_particle_extra.color[0] = 2.5f;
            effect_particle_extra.color[1] = 2.5f;
            effect_particle_extra.color[2] = 2.5f;
            effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 5.0f) + 5.0f;

            Vector_Copy(work_rot, spell->rot);
            work_rot[0] = (-spell->rot[0] + 0.7853982f) -
                          (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.5707963705062866f);
            work_rot[1] = effect_wrap_angle_pi(
                (spell->rot[1] + 3.1415927410125732f + 0.7853982f) -
                (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.5707963705062866f));
            work_scale.vec[0] = 1.0f;
            work_scale.vec[1] = 1.0f;
            work_scale.vec[2] = 1.0f;
            work_color.vec[0] = 128.0f;
            work_color.vec[1] = 128.0f;
            work_color.vec[2] = 128.0f;
            effect_spawn_particle(0xF, 0x20, spell->pos, work_rot, work_scale.vec, work_color.vec);
        }
    }

    if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        sound_ops_a_play_se_3d(0x1F8, 0x3C006C, spell->pos, 2560.0f);

        for (i = 0; i < 6; i++) {
            effect_particle_params.life = 0x30;
            effect_particle_params.fade = 0x10;
            effect_particle_params.param_08 = 0;
            effect_particle_params.ctrl.raw = 0U;
            if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
                effect_particle_params.param_0C = (s32)floor_y;
            } else {
                effect_particle_params.param_0C = 0xF423F;
            }
            effect_particle_extra.color[0] = 2.5f;
            effect_particle_extra.color[1] = 2.5f;
            effect_particle_extra.color[2] = 2.5f;
            effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.0f) + 3.0f;

            Vector_Copy(work_rot, spell->rot);
            work_rot[0] = 0.0f;
            work_rot[1] = effect_wrap_angle_pi(
                (spell->rot[1] + 3.1415927410125732f + 0.7853982f) -
                (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.5707963705062866f));
            scale_val = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.25) + 0.25);
            work_scale.vec[0] = scale_val;
            work_scale.vec[1] = scale_val;
            work_scale.vec[2] = scale_val;
            work_color.vec[0] = 128.0f;
            work_color.vec[1] = 128.0f;
            work_color.vec[2] = 128.0f;
            effect_particle_extra.param_10 = scale_val / 48.0f;
            effect_spawn_particle(0x28, 0x21, spell->pos, work_rot, work_scale.vec, work_color.vec);
        }
    }

    if ((game_frame_counter & 3U) == 0U) {
        effect_particle_params.life = 0x10;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 128.0f;
        effect_particle_extra.color[2] = 128.0f;
        Vector_Copy(work_pos, spell->pos);
        work_pos[0] += 32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f);
        work_pos[1] += 32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f);
        work_pos[2] += 32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f);
        work_scale.vec[0] = 0.0f;
        scale_yz = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.5f) + 0.15f;
        work_scale.vec[1] = scale_yz;
        work_scale.vec[2] = scale_yz;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 0.0f;
        work_color.vec[2] = 0.0f;
        effect_spawn_particle(0x21, 0x10, work_pos, work_rot, work_scale.vec, work_color.vec);
    }
}
