/* Nova burst orb update, orb A initialization and flare, and bolt-arc beam emitter updates. */
#include "common.h"
#include "effect/effect_orb_emitters.h"
#include <math.h>
#include <stdlib.h>

void effect_nova_orb_update(EffectOrbSpell *spell) {
    f32 effect_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectOrbVec4 scale;
    EffectOrbVec4 color;
    f32 floor_y;
    f32 scale_ratio;
    f32 aura_angle;
    f32 aura_scale;
    f32 spark_scale;
    f32 spark_speed;
    f32 fade_rgb;
    f32 ground_scale;
    u32 frame_count;
    s32 floor_hit;
    s32 i;
    EffectOrbSpell *child_spell;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    if (spell->timer == 0xC8U) {
        effect_particle_params.life = 4;
        effect_w29_b_spawn_spell(0xC, spell->pos, spell->rot, spell->kind, 0);
    }

    if (spell->timer < 0xB9U) {
        if (spell->timer == 0xB8U) {
            spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x210, 0x48006C, spell->pos, 2560.0f);
        }

        if (spell->timer >= 0x41U) {
            effect_spell_state_funcs[0](spell);
        } else if (spell->timer == 0x40U) {
            for (i = 0; i < 32; i++) {
                spawn_rot[0] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.1415927410125732f) + (-1.5707963705062866f);
                spawn_rot[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
                child_spell = effect_w29_b_spawn_spell(8, spell->pos, spawn_rot, spell->kind, spell->flags);
                child_spell->meta = spell_def_table + 0x100;
            }
            Sound_StopOrFadeSeSlot(spell->se_slot, 0);
            sound_ops_a_play_se_3d(0x1FB, 0x430080, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x1FB, 0x400080, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x1FB, 0x3C0080, spell->pos, 2560.0f);
        } else {
            fade_rgb = 2.0f * (f32)spell->timer;
            color.vec[0] = fade_rgb;
            color.vec[1] = fade_rgb;
            color.vec[2] = fade_rgb;
        }

        if (spell->timer < 0x41U) {
            scale_ratio = (f32)spell->timer * 0.015625f;
        } else {
            scale_ratio = 1.0f;
        }

        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_params.fade = 0;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        spawn_rot[2] = (f32)(3.1415927410125732 - (((f64)(f32)(game_frame_counter & 7U) * 0.125) * 6.2831854820251465));
        scale.vec[0] = scale_ratio;
        scale.vec[1] = scale_ratio;
        scale.vec[2] = scale_ratio;
        effect_spawn_particle(0xD, 9, spell->pos, spawn_rot, scale.vec, color.vec);

        aura_angle = (f32)(3.1415927410125732 - (((f64)(f32)(game_frame_counter & 0x1FU) * 0.03125) * 6.2831854820251465));
        aura_scale = (scale_ratio * 4.0f) * ((sinf(aura_angle) * 0.4f) + 1.0f);
        spawn_rot[2] = 0.0f;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        scale.vec[0] = aura_scale;
        scale.vec[1] = aura_scale;
        scale.vec[2] = aura_scale;
        menu_spell_get_palette_color(color.vec, 4, 0.75f);
        effect_spawn_particle(0x22, 9, spell->pos, spawn_rot, scale.vec, color.vec);

        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        menu_spell_get_palette_color(color.vec, 4, 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        spark_scale = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.25f) + 0.1f;
        scale.vec[0] = spark_scale;
        scale.vec[1] = spark_scale;
        scale.vec[2] = spark_scale;
        spark_speed = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.0f) + 2.0f;
        effect_particle_extra.param_00 = spark_speed;
        effect_particle_extra.param_04 = (spark_speed * -0.25f) / (f32)effect_particle_params.life;
        spawn_rot[2] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
        effect_spawn_particle(0x25, 0xC, spell->pos, spawn_rot, scale.vec, color.vec);

        Timer_GetTicks();
        floor_hit = core_find_stage_floor_y(spell->pos, &floor_y);
        Timer_GetTicks();
        frame_count = game_frame_counter;

        if ((floor_hit != 2) && (floor_hit != 0)) {
            effect_particle_params.life = 1;
            effect_particle_params.fade = 0;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.param_0C = 0.0f;
            effect_particle_extra.param_04 = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            Vector_Copy(effect_pos, spell->pos);
            effect_pos[1] = floor_y - 5.0f;
            spawn_rot[0] = 1.5707963705062866f;
            spawn_rot[1] = 0.0f;
            spawn_rot[2] = 0.0f;
            spawn_rot[3] = 1.0f;
            ground_scale = (sinf(((f32)(game_frame_counter & 0x1FU) * 0.03125f) * 6.2831854820251465f) + 2.0f) * 3.0f;
            scale.vec[0] = ground_scale;
            scale.vec[1] = ground_scale;
            scale.vec[2] = ground_scale;
            menu_spell_get_palette_color(color.vec, 4, 0.64f);
            effect_spawn_particle(0x22, 0xA, effect_pos, spawn_rot, scale.vec, color.vec);
        }

        if ((frame_count & 3U) == 0) {
            effect_particle_params.life = 0x40;
            effect_particle_params.fade = 0x20;
            effect_particle_params.param_0C = 0xF423F;
            effect_particle_params.ctrl = 0;
            effect_particle_params.param_08 = 0;
            effect_particle_extra.param_00 = 2.0f;
            effect_particle_extra.color[0] = 4.0f;
            effect_particle_extra.param_10 = 0.005f;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.color[1] = 4.0f;
            spawn_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.5235988f;
            spawn_rot[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + (-3.1415927410125732f);
            spawn_rot[2] = 0.0f;
            scale.vec[0] = 0.32f;
            scale.vec[1] = 0.32f;
            scale.vec[2] = 0.32f;
            effect_spawn_particle(0x22, 0x20, spell->pos, spawn_rot, scale.vec, color.vec);
        }

        if ((spell->timer - 0x40U) < 0x11U) {
            color.vec[0] = 255.0f;
            color.vec[1] = 255.0f;
            color.vec[2] = 255.0f;
            effect_w33_c_spawn_camera_flash(color.vec, (f32)(0x50U - spell->timer) * 0.03125f);
        }

        if (spell->timer < 0x40U) {
            color.vec[0] = 255.0f;
            color.vec[1] = 255.0f;
            color.vec[2] = 255.0f;
            effect_w33_c_spawn_camera_flash(color.vec, (f32)spell->timer * 0.0078125f);
        }
    }
}

void effect_orb_a_init(EffectOrbSpell *spell) {
    effect_w46_e_bind_spell_target(spell);
    spell->pos[0] -= (sinf(spell->rot[1]) * 32.0f) * cosf(spell->rot[0]);
    spell->pos[1] -= sinf(spell->rot[0]) * 32.0f;
    spell->pos[2] -= (cosf(spell->rot[1]) * 32.0f) * cosf(spell->rot[0]);
    spell->active_flag = 1;
    spell->max_timer = 0x3C;
    spell->timer = 0x3C;
    spell->sub_timer = 0;
    spell->state = 0;
}

void effect_orb_a_flare(EffectOrbSpell *spell) {
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectOrbVec4 scale;
    EffectOrbVec4 color;
    s32 i;

    scale = effect_scale_one_vec4;
    color = player_burst_spark_color_vec4;

    effect_w29_b_set_spell_faction(spell, 0);

    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 2;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 7.2f;
    effect_spawn_particle(0x22, 0x10, spell->pos, spawn_rot, scale.vec, color.vec);

    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_00 = 10.0f;
    effect_particle_params.life = 0xF;
    effect_particle_params.fade = 5;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 127.0f;
    effect_particle_extra.color[1] = 127.0f;
    effect_particle_extra.color[2] = 96.0f;
    spawn_rot[0] = 0.0f;
    spawn_rot[1] = 0.0f;
    spawn_rot[3] = 1.0f;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 1.0f;
    scale.vec[2] = 1.0f;
    scale.vec[3] = 1.0f;
    color.vec[0] = 48.0f;
    color.vec[1] = 48.0f;
    color.vec[2] = 32.0f;
    color.vec[3] = 128.0f;

    for (i = 0; i < 6; i++) {
        spawn_rot[2] = ((((f32)i / 6.0f) + (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.5235988f)) * 6.2831854820251465f) + (-1.5707963705062866f);
        effect_spawn_particle(0x21, 0xC, spell->pos, spawn_rot, scale.vec, color.vec);
    }
}

void effect_orb_b_beam_update(EffectOrbSpell *spell) {
    EffectOrbBoltIdTable bolt_ids;
    f32 rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 start_pos[4];
    f32 end_pos[4];
    EffectOrbVec4 scale;
    EffectOrbVec4 color;
    f32 beam_dist;
    f32 bolt_scale;

    bolt_ids = effect_bolt_particle_ids;

    start_pos[0] = spell->start_pos[0];
    start_pos[1] = spell->start_pos[1];
    start_pos[2] = spell->start_pos[2];
    start_pos[3] = 1.0f;

    end_pos[0] = spell->end_pos[0];
    end_pos[1] = spell->end_pos[1];
    end_pos[2] = spell->end_pos[2];
    end_pos[3] = 1.0f;

    scale = effect_scale_one_vec4;
    color = effect_bolt_glow_color_vec4;

    effect_aim_rot_toward(start_pos, rot, end_pos, 3.1415927410125732f);
    beam_dist = Vec_Distance3D(start_pos, end_pos);

    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    effect_particle_extra.param_00 = beam_dist;
    effect_particle_extra.param_04 = end_pos[0];
    effect_particle_extra.param_08 = end_pos[1];
    effect_particle_extra.param_0C = end_pos[2];
    effect_particle_params.param_08 = 3;
    effect_particle_params.param_10 = 1;
    effect_particle_params.param_14 = 0x64;
    effect_particle_params.fade = 0;
    effect_particle_params.param_18 = 0;

    bolt_scale = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.2f) + 0.8f;
    scale.vec[0] = bolt_scale;
    scale.vec[1] = bolt_scale;
    scale.vec[2] = bolt_scale;
    menu_spell_get_palette_color(color.vec, 4, 2.0f);

    effect_spawn_particle(bolt_ids.ids[rand() % 4], 0x3A, start_pos, rot, scale.vec, color.vec);
}
