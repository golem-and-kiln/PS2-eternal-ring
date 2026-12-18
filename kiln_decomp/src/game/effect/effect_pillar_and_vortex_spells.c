/* Pillar charge/fade states, burst/spark emitters, and floor vortex spell update handlers. */
#include "common.h"
#include "effect/effect_pillar_and_vortex_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_burst_emitter_update(EffectPillarVortexSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectPillarVortexVec4 work_scale;
    EffectPillarVortexVec4 work_color;
    f32 scale_val;
    f32 rand_unit;
    s32 i;

    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 0x10;
    effect_particle_params.param_08 = 0;
    work_scale = effect_scale_one_vec4;
    work_color = effect_color_cool_64_vec4;
    effect_particle_params.param_0C = spell->state;
    effect_particle_params.ctrl.raw = 0U;

    rand_unit = (f32)(rand() & 0xFFFF) * 0.000015258789f;
    effect_particle_extra.param_10 = 0.05f;
    effect_particle_extra.color[0] = 0.0f;
    effect_particle_extra.color[1] = 0.0f;
    effect_particle_extra.color[2] = 0.0f;
    effect_particle_extra.param_00 = (rand_unit * 5.0f) + 4.0f;

    Vector_Copy(work_vel, spell->rot);
    work_vel[1] = 0.0f;
    work_vel[2] = 0.0f;

    for (i = 3; i >= 0; i--) {
        work_vel[0] = ((f32)(rand() & 0xFFFF) * 0.000015258789f) * 1.5707963705062866f;
        scale_val = ((f32)(rand() & 0xFFFF) * 0.000015258789f) + 0.5f;
        work_scale.vec[0] = scale_val;
        work_scale.vec[1] = scale_val;
        work_scale.vec[2] = scale_val;
        effect_spawn_particle(0xA, 0x20, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    effect_particle_params.life = 8;
    effect_particle_params.fade = 6;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[1] = 128.0f;
    effect_particle_extra.color[2] = 128.0f;

    work_pos[0] = spell->pos[0];
    work_pos[1] = (f32)spell->state;
    work_pos[2] = spell->pos[2];
    effect_particle_extra.param_10 = 1.5707963705062866f;

    rand_unit = (f32)(rand() & 0xFFFF) * 0.000015258789f;
    work_vel[0] = 1.5707963705062866f;
    work_vel[1] = (rand_unit * 6.2831854820251465f) + -3.1415927410125732f;
    work_vel[2] = 0.0f;
    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 16.0f;
    work_color.vec[0] = 64.0f;
    work_color.vec[1] = 64.0f;
    work_color.vec[2] = 64.0f;
    effect_spawn_particle(0x1A, 0x12, work_pos, work_vel, work_scale.vec, work_color.vec);
}

void effect_pillar_charge_update(EffectPillarVortexSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectPillarVortexVec4 work_scale;
    EffectPillarVortexVec4 work_color;
    f32 brightness;

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.fade = 0;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;
    brightness = ((f32)(0xF0U - spell->timer) * 128.0f) / 240.0f;
    work_scale.vec[1] = 1.0f;
    work_color.vec[0] = brightness;
    work_color.vec[1] = brightness;
    work_color.vec[2] = brightness;

    Vector_Copy(work_pos, spell->pos);
    work_pos[1] = -1.0f;
    effect_spawn_particle(0x2C, 0xA, work_pos, work_rot, work_scale.vec, work_color.vec);

    if (spell->timer == 1U) {
        spell->timer = 0x208U;
        spell->scale = 0.0f;
        spell->state++;
    }
}

void effect_pillar_fade_update(EffectPillarVortexSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectPillarVortexVec4 work_scale;
    EffectPillarVortexVec4 work_color;
    f32 brightness;

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.fade = 0;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;
    work_rot[1] = 1.5707963705062866f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;

    work_scale.vec[1] = 1.5f;
    if (spell->timer >= 0x3DU) {
        brightness = (((f32)(0x4BU - spell->timer) / 15.0f) * 190.0f) + 64.0f;
    } else {
        brightness = ((f32)spell->timer / 60.0f) * 255.0f;
    }

    work_color.vec[0] = brightness;
    work_color.vec[1] = brightness;
    work_color.vec[2] = brightness;
    effect_spawn_particle(0x2B, 0xA, spell->pos, work_rot, work_scale.vec, work_color.vec);
}

void effect_radial_spark_burst_update(EffectPillarVortexSpell *spell) {
    EffectPillarVortexVec4 work_scale;
    EffectPillarVortexVec4 work_color;
    f32 angle;
    s32 i;
    s32 j;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_127_128_vec4;
    effect_particle_params.ctrl.raw = 0U;

    for (i = 0; i < 6; i++) {
        angle = (((f32)i * 6.2831854820251465f) / 6.0f) + -3.1415927410125732f;
        spell->rot[1] = angle;
        spell->pos[0] = sinf(angle) * 160.0f;
        spell->pos[1] = -100.0f;
        spell->pos[2] = cosf(spell->rot[1]) * 160.0f;
        effect_particle_params.fade = rand() % 6;
        effect_particle_extra.color[0] = (2.0f * ((f32)(rand() & 0xFFFF) * 0.000015258789f)) + 1.0f;

        for (j = 0xF; j >= 0; j--) {
            effect_spawn_particle(2, 0x2F, spell->pos, spell->rot, work_scale.vec, work_color.vec);
        }
    }
}

void effect_periodic_spark_emitter_update(EffectPillarVortexSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectPillarVortexVec4 work_scale;
    EffectPillarVortexVec4 work_color;
    f32 scale_val;
    f32 yaw_unit;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_127_128_vec4;

    if ((game_frame_counter % spell->sub_timer) == 0U) {
        work_vel[0] = (f32)(((f64)((f32)(rand() & 0xFFFF) * 0.000015258789f) * effect_spark_pitch_span_dp) +
                            effect_spark_pitch_base_dp);
        work_vel[1] = 0.0f;
        yaw_unit = (f32)(rand() & 0xFFFF) * 0.000015258789f;

        effect_particle_params.life = spell->state;
        scale_val = spell->scale;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_00 = spell->speed;
        effect_particle_extra.param_10 = 0.0375f;

        work_vel[2] = yaw_unit * 6.2831854820251465f;
        work_scale.vec[0] = scale_val;
        work_scale.vec[1] = scale_val;
        work_scale.vec[2] = scale_val;
        work_color.vec[0] = 127.0f;
        work_color.vec[1] = 127.0f;
        work_color.vec[2] = 127.0f;
        work_color.vec[3] = 127.0f;

        if (spell->max_timer != 0) {
            effect_particle_params.ctrl.bytes[2] = 4U;
        } else {
            effect_particle_params.ctrl.bytes[2] = 0U;
        }

        effect_spawn_particle(5, 0x27, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    spell->timer = 2U;
}

void effect_floor_vortex_spell_update(EffectPillarVortexSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectPillarVortexVec4 work_scale;
    EffectPillarVortexVec4 work_color;
    f32 *spawn_pos;
    f32 height_scale = 1.0f;
    f32 orbit_x;
    f32 orbit_z;
    u32 angle_idx;
    u32 frame;
    s32 particle_life;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    effect_w33_c_find_spell_target(spell);
    if ((spell->timer & 0x1FU) == 0U) {
        menu_spell_clear_extra(spell);
    }

    spawn_pos = spell->pos;
    if (spell->timer == 0x190U) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F9, 0x3C006C, spawn_pos, 2560.0f);
    } else if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
    }

    Vector_Copy(effect_last_spawn_pos, spawn_pos);

    if ((spell->timer >= 0x155U) || ((spell->flags.parts.high & 1U) != 0U)) {
        if (effect_spell_move_ground_fn(spell) == 1U) {
            spell->timer = 1U;
            return;
        }
    }

    if ((spell->timer - 0x79U) < 0xF9U) {
        effect_check_spell_hit(spell, 4, 0.6f);
    }

    frame = game_frame_counter;
    if ((frame & 3U) == 0U) {
        if (spell->timer < 0xF0U) {
            particle_life = (s32)((spell->timer >> 1) + 1U);
        } else {
            particle_life = 0x78;
        }

        angle_idx = (frame & 0x7FU) << 5;
        orbit_x = spell->pos[0] - (sin_cos_table[angle_idx] * 64.0f);
        orbit_z = spell->pos[2] - (sin_cos_table[angle_idx + 0x400U] * 64.0f);

        effect_particle_extra.param_00 = (work_scale.vec[0] * 0.5f) * 20.0f;
        effect_particle_extra.param_04 = orbit_x;
        effect_particle_extra.param_08 = orbit_z;
        effect_particle_params.life = particle_life;
        effect_particle_params.param_14 = 0xBB8;
        effect_particle_params.param_08 = 0;
        effect_particle_params.param_0C = 0;
        effect_particle_params.param_10 = 0;
        effect_particle_params.ctrl.raw = 0U;

        height_scale = ((f32)particle_life / 10.0f) + 1.0f;
        effect_particle_extra.param_0C = 0.3926991f;
        effect_particle_extra.param_10 = -4.0f;
        effect_particle_extra.color[0] = effect_neg_zero_f32;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;
        work_vel[0] = 0.0f;
        work_vel[1] = ((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.2831854820251465f;
        effect_spawn_particle(0x39, 0x2A, spawn_pos, work_vel, work_scale.vec, work_color.vec);

        effect_particle_extra.param_00 = 24.0f;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.life = particle_life;
        effect_particle_extra.param_04 = orbit_x;
        effect_particle_params.ctrl.bytes[3] |= 1U;
        effect_particle_params.param_0C = 0x1E;
        effect_particle_extra.param_0C = 0.3926991f;
        effect_particle_extra.param_10 = -4.0f;
        effect_particle_extra.color[0] = effect_neg_zero_f32;
        effect_particle_extra.param_08 = orbit_z;
        effect_particle_extra.color[1] = 2.0f;
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_params.param_08 = 0;

        work_scale.vec[0] = 2.0f;
        work_scale.vec[1] = 2.0f;
        work_scale.vec[2] = 2.0f;
        work_vel[1] = ((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.2831854820251465f;
        work_vel[2] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.2831854820251465f);
        menu_spell_get_palette_color(work_color.vec, 2, 1.0f);
        effect_spawn_particle(0x58, 0x29, spawn_pos, work_vel, work_scale.vec, work_color.vec);

        frame = game_frame_counter;
    }

    angle_idx = (frame & 0x7FU) << 5;
    if ((frame & 7U) == 0U) {
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.color[0] = 96.0f;
        effect_particle_extra.color[1] = 96.0f;
        effect_particle_extra.color[2] = 96.0f;

        work_vel[0] = 0.0f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;
        work_scale.vec[0] = 1.0f;
        work_scale.vec[1] = height_scale;
        work_color.vec[0] = 96.0f;
        work_color.vec[1] = 96.0f;
        work_color.vec[2] = 96.0f;

        Vector_Copy(work_pos, spawn_pos);
        work_pos[0] = spell->pos[0] - (sin_cos_table[angle_idx] * 64.0f);
        work_pos[1] -= 5.0f;
        work_pos[2] = spell->pos[2] - (sin_cos_table[angle_idx + 0x400U] * 64.0f);
        effect_spawn_particle(0x29, 0x12, work_pos, work_vel, work_scale.vec, work_color.vec);
    }

    if (spell->timer >= 0x3DU) {
        effect_particle_params.param_08 = (s32)spell->pos[1];
        effect_particle_extra.param_00 = 10.0f;
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0xF;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = -0.3333333432674408f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_10 = 25.0f;
        effect_particle_extra.color[0] = 96.0f;
        effect_particle_extra.color[1] = 96.0f;
        effect_particle_extra.color[2] = 80.0f;

        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 4.0f;
        work_color.vec[0] = 96.0f;
        work_color.vec[1] = 96.0f;
        work_color.vec[2] = 80.0f;
        work_vel[0] = 0.0f;
        work_vel[1] = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.2831854820251465f) + -3.1415927410125732f;
        work_vel[2] = 0.0f;
        work_pos[0] = spell->pos[0] - (sin_cos_table[angle_idx] * 64.0f);
        work_pos[1] = spell->pos[1];
        work_pos[2] = spell->pos[2] - (sin_cos_table[angle_idx + 0x400U] * 64.0f);
        effect_spawn_particle(0xC, 0x2C, work_pos, work_vel, work_scale.vec, work_color.vec);
    }
}
