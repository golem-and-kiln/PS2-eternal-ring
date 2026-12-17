/* Target-binding orb spell state handlers and camera-centered swirling aura burst spell. */
#include "common.h"
#include "effect/effect_bind_orb_and_camera_aura_spells.h"
#include <math.h>
#include <stdlib.h>

static f32 effect_bind_orb_rand_unit(void) {
    return (f32)(rand() & 0xFFFF) * 0.000015258789f;
}

static void effect_emit_bind_orb_layers(
    EffectBindOrbSpell *spell,
    f32 orb_scale,
    f32 color_scale,
    f32 *work_vel,
    EffectBindOrbVec4 *work_scale,
    EffectBindOrbVec4 *work_color
) {
    f32 pitch_angle;
    f32 yaw_angle;

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.fade = 0;

    work_scale->vec[0] = orb_scale;
    work_scale->vec[1] = orb_scale;
    work_scale->vec[2] = orb_scale;
    menu_spell_get_palette_color(work_color->vec, 2, color_scale);

    yaw_angle = 3.1415927410125732f - (((f32)(game_frame_counter % 192U) / 192.0f) * 6.2831854820251465f);
    work_vel[0] = 3.1415927410125732f - (((f32)(game_frame_counter & 0x7FU) * 0.0078125f) * 6.2831854820251465f);
    work_vel[1] = yaw_angle;
    work_vel[2] = 0.0f;
    effect_spawn_particle(0x19, 0xA, spell->pos, work_vel, work_scale->vec, work_color->vec);

    pitch_angle = 1.5707963705062866f - (((f32)(game_frame_counter & 0x7FU) * 0.0078125f) * 6.2831854820251465f);
    if (pitch_angle > 3.1415927410125732f) {
        pitch_angle -= 6.2831854820251465f;
    } else if (pitch_angle < -3.1415927410125732f) {
        pitch_angle += 6.2831854820251465f;
    }

    work_vel[0] = pitch_angle;
    work_vel[1] = 3.1415927410125732f - (((f32)(game_frame_counter % 192U) / 192.0f) * 6.2831854820251465f);
    work_vel[2] = 0.0f;
    effect_spawn_particle(0x19, 0xA, spell->pos, work_vel, work_scale->vec, work_color->vec);
}

void effect_bind_orb_cast_update(EffectBindOrbSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 2;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }

    if (spell->timer < 2U) {
        spell->max_timer = 0x79U;
        spell->state = 1;
        spell->timer = 0x79U;
        sound_ops_a_play_se_3d(0x1FB, 0x36006C, spell->pos, 2560.0f);
    }
}

void effect_bind_orb_seek_update(EffectBindOrbSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBindOrbVec4 work_scale;
    EffectBindOrbVec4 work_color;
    f32 orb_scale;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (effect_check_spell_hit(spell, 2, 0.0f) != 0) {
        spell->state = 2;
        spell->timer = 0x12DU;
        spell->target_scale = ring_cast_e_get_target_scale(spell);
        effect_w29_b_max_actor_mark(spell->target, 0x12C);
        sound_ops_a_play_se_3d(0x209, 0x43006C, spell->pos, 2560.0f);
        return;
    }

    if (spell->timer < 0x1EU) {
        orb_scale = (f32)spell->timer / 30.0f;
    } else {
        orb_scale = (sin_cos_table[(spell->timer & 0x3FU) << 6] * 0.05f) + 0.95f;
    }

    spell->pos[1] += sinf(((f32)(spell->timer & 0x3FU) * 0.015625f) * 6.2831854820251465f) * 0.5f;
    effect_emit_bind_orb_layers(spell, orb_scale, 1.0f, work_vel, &work_scale, &work_color);
}

void effect_bind_orb_hold_update(EffectBindOrbSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBindOrbVec4 work_scale;
    EffectBindOrbVec4 work_color;
    EffectBindOrbActorSlot *target;
    EffectBindOrbActorData *target_actor;
    f32 pulse_scale;
    f32 orb_scale;
    f32 pull_steps;

    pulse_scale = (sin_cos_table[(spell->timer & 0x1FU) << 7] * 0.25f) + 0.75f;
    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    target = spell->target;
    if ((target != NULL) && (target->health <= 0)) {
        effect_w29_b_max_actor_mark(target, 0);
    }

    if (spell->timer >= 0x10FU) {
        if (target == NULL) {
            spell->timer = 0x1EU;
            return;
        }

        target_actor = target->actor;
        pull_steps = (f32)(spell->timer - 0x10EU);
        spell->pos[0] += (target_actor->pos[0] - spell->pos[0]) / pull_steps;
        spell->pos[1] += ((target_actor->pos[1] - (target_actor->height * 0.5f)) - spell->pos[1]) / pull_steps;
        spell->pos[2] += (target_actor->pos[2] - spell->pos[2]) / pull_steps;
        orb_scale = (((spell->target_scale - 1.0f) / 30.0f) * (f32)(0x12CU - spell->timer)) + 1.0f;
    } else if (spell->timer < 0x1EU) {
        orb_scale = spell->target_scale * ((f32)spell->timer / 30.0f);
    } else {
        if (effect_w33_c_follow_target_center(spell) != 0) {
            spell->timer = 0x1EU;
            return;
        }
        orb_scale = spell->target_scale;
    }

    effect_emit_bind_orb_layers(spell, orb_scale, pulse_scale, work_vel, &work_scale, &work_color);
}

void effect_camera_aura_burst_update(EffectBindOrbSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBindOrbVec4 work_scale;
    EffectBindOrbVec4 work_color;
    f32 spark_scale;
    s32 particle_life;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if ((spell->timer & 0x1FU) == 0U) {
        menu_spell_clear_extra(spell);
    }

    if (spell->timer == 0x168U) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F9, 0x3C006C, spell->pos, 2560.0f);
    } else if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    Vector_Copy(spell->pos, game_camera);
    spell->pos[1] = player_eye_height_offset[0];
    effect_check_spell_hit(spell, 2, 0.6f);

    particle_life = (spell->timer < 0xF0U) ? (s32)((spell->timer >> 1) + 1U) : 0x78;

    if ((spell->timer & 7U) == 0U) {
        effect_particle_params.life = particle_life;
        effect_particle_params.param_08 = 0;
        effect_particle_params.param_0C = 0x1E;
        effect_particle_params.ctrl.bytes[3] |= 0x11U;

        effect_particle_extra.param_00 = (effect_bind_orb_rand_unit() * 128.0f) + 64.0f;
        effect_particle_extra.param_04 = spell->pos[0];
        effect_particle_extra.param_08 = spell->pos[2];
        effect_particle_extra.param_0C = 0.1745329350233078f;
        effect_particle_extra.param_10 = -4.0f;
        effect_particle_extra.color[0] = effect_neg_zero_alt_f32;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;

        spark_scale = effect_bind_orb_rand_unit() + 0.5f;
        work_scale.vec[0] = spark_scale;
        work_scale.vec[1] = spark_scale;
        work_scale.vec[2] = spark_scale;
        work_vel[1] = effect_bind_orb_rand_unit() * 6.2831854820251465f;
        work_vel[2] = 3.1415927410125732f - (effect_bind_orb_rand_unit() * 6.2831854820251465f);
        menu_spell_get_palette_color(work_color.vec, 4, 1.0f);
        effect_spawn_particle(0x5D, 0x29, spell->pos, work_vel, work_scale.vec, work_color.vec);

        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.life = particle_life;
        effect_particle_params.param_0C = 0x1E;
        effect_particle_params.param_14 = 0xFA;
        effect_particle_params.ctrl.bytes[3] |= 0x11U;
        effect_particle_params.param_08 = 0;
        effect_particle_params.param_10 = 0xFA;

        effect_particle_extra.param_00 = (effect_bind_orb_rand_unit() * 32.0f) + 224.0f;
        work_scale.vec[0] = 0.1f;
        work_scale.vec[1] = 0.1f;
        work_scale.vec[2] = 0.1f;
        effect_particle_extra.param_04 = spell->pos[0];
        effect_particle_extra.param_08 = spell->pos[2];
        effect_particle_extra.param_0C = 0.1745329350233078f;
        effect_particle_extra.param_10 = -3.0f;
        effect_particle_extra.color[0] = 0.01f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;

        work_vel[1] = effect_bind_orb_rand_unit() * 6.2831854820251465f;
        work_vel[2] = 3.1415927410125732f - (effect_bind_orb_rand_unit() * 6.2831854820251465f);
        menu_spell_get_palette_color(work_color.vec, 4, 1.0f);
        effect_spawn_particle(0x12, 0x2A, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    if ((spell->timer & 0xFU) == 0U) {
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.param_14 = 0x7D0;
        effect_particle_params.param_10 = 0x7D0;
        effect_particle_params.ctrl.bytes[3] |= 0x11U;

        effect_particle_extra.param_00 = effect_bind_orb_rand_unit() * 24.0f;
        work_scale.vec[0] = 2.0f;
        work_scale.vec[1] = 2.0f;
        work_scale.vec[2] = 2.0f;
        effect_particle_extra.param_04 = spell->pos[0];
        effect_particle_extra.param_08 = spell->pos[2];
        effect_particle_extra.param_0C = 0.5235988f;
        effect_particle_extra.param_10 = -3.0f;
        effect_particle_extra.color[0] = 0.01f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;

        work_vel[0] = 0.0f;
        work_vel[2] = 0.0f;
        work_vel[1] = effect_bind_orb_rand_unit() * 6.2831854820251465f;
        menu_spell_get_palette_color(work_color.vec, 4, 1.0f);
        effect_spawn_particle(0x5B, 0x2A, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }
}
