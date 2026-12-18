/* Radial shockwave burst, dual-burst stream, and ground-dash trail spell handlers. */
#include "common.h"
#include "effect/effect_ground_dash_and_burst_spells.h"
#include <stdlib.h>

static f32 effect_rand_unit(void) {
    return (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f);
}

static f32 effect_wrap_angle_pi(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

void effect_radial_shockwave_burst_emit(EffectGroundDashSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectGroundDashVec4 work_scale;
    EffectGroundDashVec4 work_color;
    f32 ring_scale;
    f32 spark_speed;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 2, 1.0f);
    sound_ops_a_play_se_3d(0x208, 0x430040, spell->pos, 2560.0f);

    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[1] = 96.0f;
    effect_particle_extra.color[2] = 96.0f;
    work_color.vec[0] = 192.0f;
    work_color.vec[1] = 144.0f;
    work_color.vec[2] = 144.0f;

    for (i = 0; i < 0x10; i++) {
        ring_scale = (effect_rand_unit() * 0.25f) + 0.1f;
        work_scale.vec[0] = ring_scale;
        work_scale.vec[1] = ring_scale;
        work_scale.vec[2] = ring_scale;
        work_vel[2] = ((f32)i * 6.2831854820251465f) * 0.0625f;
        spark_speed = (effect_rand_unit() * 6.0f) + 2.0f;
        effect_particle_extra.param_00 = spark_speed;
        effect_particle_extra.param_04 = (spark_speed * -0.25f) / (f32)effect_particle_params.life;
        effect_spawn_particle(0x25, 0xC, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    effect_particle_extra.param_10 = 0.0f;
    effect_particle_params.life = 8;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.color[0] = 160.0f;
    effect_particle_extra.color[1] = 176.0f;
    effect_particle_extra.color[2] = 192.0f;
    work_vel[0] = 0.0f;
    work_vel[1] = 0.0f;
    work_vel[2] = 0.0f;
    work_vel[3] = 1.0f;
    work_color.vec[0] = 64.0f;
    work_color.vec[1] = 64.0f;
    work_color.vec[2] = 96.0f;

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 2.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 4.0f;
    effect_spawn_particle(0x22, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 3.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);
}

void effect_bound_dash_spell_init(EffectGroundDashSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->max_timer = 0xA;
    spell->active_flag = 1;
    spell->orbit_angle_y = spell->rot[1];
    spell->timer = 0xAU;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->particle = NULL;
}

void effect_dual_burst_charge_update(EffectGroundDashSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 2;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }
    if (spell->timer < 2U) {
        spell->state = 1;
        spell->max_timer = 0x2D;
        spell->timer = 0x2DU;
        sound_ops_a_play_se_3d(0x1FB, 0x50006C, spell->pos, 2560.0f);
    }
}

void effect_dual_burst_stream_update(EffectGroundDashSpell *spell) {
    EffectGroundDashVec4 work_scale;
    EffectGroundDashVec4 work_color;
    EffectGroundDashParticleNode *particle;
    u32 frame_phase;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (effect_check_spell_hit(spell, 2, 0.8f) != 0) {
        player_w50_d_emit_dual_burst(spell);
    }
    if ((spell->timer & 0x1FU) == 0U) {
        menu_spell_clear_extra(spell);
    }

    frame_phase = game_frame_counter % 6U;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    work_scale.vec[0] = 1.0f;
    work_scale.vec[1] = 1.0f;
    work_scale.vec[2] = 1.0f;
    effect_particle_extra.param_08 = (((f32)frame_phase / 6.0f) * 6.2831854820251465f) - 3.1415927410125732f;
    menu_spell_get_palette_color(work_color.vec, 2, 1.0f);

    particle = effect_spawn_particle(0x37, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    spell->particle = particle;
    if (particle != NULL) {
        particle->owner->life_source->start_time = ((f32)(spell->timer & 7U) * 6.2831854820251465f) * 0.125f;
    }
}

void effect_ground_dash_charge_update(EffectGroundDashSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 3;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }
    if (spell->timer < 2U) {
        spell->state = 1;
        spell->timer = 0x83U;
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F7, 0x3C006C, spell->pos, 2560.0f);
        spell->max_timer = (s32)spell->timer;
    }
}

void effect_ground_dash_trail_update(EffectGroundDashSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectGroundDashVec4 work_scale;
    EffectGroundDashVec4 work_color;
    f32 angle_y;
    f32 trail_scale;
    f32 life_float;
    f32 color_fade_step;
    s32 hit_result;
    s32 variant;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }
    if (effect_spell_move_ground_fn(spell) == 1U) {
        spell->timer = 1U;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        return;
    }

    hit_result = effect_check_spell_hit(spell, 2, 0.7f);
    switch (hit_result) {
        case 0x100:
            spell->timer = 1U;
            Sound_StopOrFadeSeSlot(spell->se_slot, 0);
            return;
        case 1:
        case 0x200:
            spell->timer = 0x78U;
            spell->state = 2;
            Sound_StopOrFadeSeSlot(spell->se_slot, 0);
            effect_w29_b_max_actor_mark(spell->target, 0x78);
            break;
        default:
            break;
    }

    if ((game_frame_counter & 7U) == 0U) {
        for (i = 0; i < 5; i++) {
            effect_particle_params.life = 0x10;
            effect_particle_params.fade = 8;
            effect_particle_params.param_08 = 0x1E;
            effect_particle_params.param_0C = (s32)spell->pos[1];
            effect_particle_extra.param_00 = 0.0f;
            effect_particle_extra.param_10 = (effect_rand_unit() * 1.5f) + 0.5f;

            work_vel[0] = (effect_rand_unit() * 0.7853982f) + 0.19634954631328583f;
            angle_y = (spell->rot[1] - 0.7853982f) + (effect_rand_unit() * 1.5707963705062866f);
            work_vel[1] = effect_wrap_angle_pi(angle_y);

            work_pos[0] = spell->pos[0] + (25.0f - (effect_rand_unit() * 50.0f));
            work_pos[1] = spell->pos[1] + (25.0f - (effect_rand_unit() * 50.0f));
            work_pos[2] = spell->pos[2] + (25.0f - (effect_rand_unit() * 50.0f));

            variant = rand() % 2;
            effect_particle_params.ctrl.raw = 0U;
            work_scale.vec[0] = 0.0f;
            work_scale.vec[1] = 0.0f;
            work_scale.vec[2] = 0.0f;
            work_color.vec[0] = 64.0f;
            work_color.vec[1] = 64.0f;
            work_color.vec[2] = 64.0f;
            effect_particle_extra.color[0] = 128.0f;
            effect_particle_extra.color[1] = 128.0f;
            effect_particle_extra.color[2] = 128.0f;
            effect_particle_params.ctrl.bytes[3] = 0U;
            effect_spawn_particle(variant + 0x27, 0x1B, work_pos, work_vel, work_scale.vec, work_color.vec);
        }

        effect_particle_extra.param_10 = 0.0f;
        effect_particle_params.life = 0x40;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.color[0] = 32.0f;
        effect_particle_extra.color[1] = 32.0f;
        effect_particle_extra.color[2] = 32.0f;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 0.0f;
        work_color.vec[2] = 0.0f;
        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 8.0f;
        work_scale.vec[2] = 0.0f;

        Vector_Copy(work_pos, spell->pos);
        work_pos[0] -= 128.0f - (effect_rand_unit() * 256.0f);
        work_pos[1] -= (effect_rand_unit() * 64.0f) + 128.0f;
        work_pos[2] -= 128.0f - (effect_rand_unit() * 256.0f);
        menu_spell_get_palette_color(work_color.vec, 4, 0.0f);
        effect_spawn_particle(0xC, 0x10, work_pos, spell->rot, work_scale.vec, work_color.vec);
    }

    if ((game_frame_counter & 1U) == 0U) {
        effect_particle_params.life = 0x20;
        effect_particle_params.param_0C = 0xF423F;
        effect_particle_params.fade = 0x18;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.param_08 = 0;
        effect_particle_extra.param_00 = (effect_rand_unit() * 4.0f) + 8.0f;

        trail_scale = effect_rand_unit();
        work_scale.vec[0] = trail_scale;
        work_scale.vec[1] = trail_scale;
        work_scale.vec[2] = trail_scale;
        menu_spell_get_palette_color(work_color.vec, 4, 1.0f);

        life_float = (f32)effect_particle_params.life;
        effect_particle_extra.param_10 = work_scale.vec[0] / life_float;
        color_fade_step = work_color.vec[0] / life_float;
        effect_particle_extra.color[0] = color_fade_step;
        effect_particle_extra.color[1] = color_fade_step;
        effect_particle_extra.color[2] = color_fade_step;

        work_vel[0] = (effect_rand_unit() * 0.7853982f) + 0.19634954631328583f;
        angle_y = (spell->rot[1] - 0.7853982f) + (effect_rand_unit() * 1.5707963705062866f);
        work_vel[1] = effect_wrap_angle_pi(angle_y);
        effect_spawn_particle(0x21, 0x20, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }
}
