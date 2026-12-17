/* Homing arc seeker, radial ring burst, cluster burst, and eruption spell update handlers. */
#include "common.h"
#include "effect/effect_cluster_and_homing_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_homing_arc_spell_update(EffectClusterHomingSpell *spell) {
    EffectClusterHomingVec4 work_scale;
    EffectClusterHomingVec4 work_color;
    EffectClusterHomingVec4 base_scale;
    EffectClusterHomingVec4 base_color;
    EffectClusterHomingSpell *child_spell;
    f32 life_ratio;
    f32 step_dist;
    s32 idx_x;
    s32 idx_y;
    s32 i;

    if ((game_frame_counter % 6U) == 0U) {
        sound_ops_a_play_se_3d(0x20A, 0x4F0040, spell->pos, 2560.0f);
    }

    if (spell->sub_timer > 0) {
        base_scale = effect_scale_one_vec4;
        base_color = effect_color_warm_gold_vec4;

        for (i = 0; i < spell->sub_timer; i++) {
            effect_particle_params.life = spell->max_timer;
            effect_particle_params.fade = 0;
            effect_particle_params.ctrl = 0U;

            work_scale = base_scale;
            work_color = base_color;

            effect_particle_extra.param_04 = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_0C = 0.0f;

            life_ratio = (f32)spell->timer / (f32)spell->max_timer;
            work_color.vec[0] *= life_ratio;
            work_color.vec[1] *= life_ratio;
            work_color.vec[2] *= life_ratio;

            work_scale.vec[0] = spell->scale_xz;
            work_scale.vec[1] = spell->scale_xz;
            work_scale.vec[2] = spell->scale_y;

            menu_spell_get_palette_color(work_color.vec, 7, 1.0f);
            effect_spawn_particle(0xB, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);

            if (spell->state != 0) {
                ring_emit_jittered_spark_particle(spell);
            }

            idx_x = (s32)((spell->rot[0] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
            idx_y = (s32)((spell->rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
            step_dist = spell->scale_y * 49.0f;

            spell->pos[0] -= (step_dist * sin_cos_table[idx_x + 0x400]) * sin_cos_table[idx_y];
            spell->pos[1] -= step_dist * sin_cos_table[idx_x];
            spell->pos[2] -= (step_dist * sin_cos_table[idx_x + 0x400]) * sin_cos_table[idx_y + 0x400];

            if (ring_steer_homing_projectile(spell) != 0) {
                spell->timer = 1U;
                return;
            }

            if (spell->spawn_chance < (rand() % 100)) {
                item_w44_c_copy_block64(&spell->max_timer, &effect_particle_params);
                effect_particle_params.param_14 = 100;
                effect_particle_extra.color[2] = 0.05f;
                if (effect_particle_extra.color[0] > 0.25f) {
                    effect_particle_extra.color[0] *= 0.75f;
                }
                if (effect_particle_extra.color[1] > 0.25f) {
                    effect_particle_extra.color[1] *= 0.75f;
                }

                ring_act_steer_target(spell, &effect_particle_extra);
                child_spell = effect_w29_b_spawn_spell(0x12, spell->pos, spell->rot, spell->kind, spell->flags);
                child_spell->meta = spell->meta;
            }
        }
    }

    spell->timer = 2U;
}

void effect_emit_radial_ring_burst(EffectClusterHomingSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectClusterHomingVec4 work_scale;
    EffectClusterHomingVec4 work_color;
    f32 speed_val;
    s32 i;

    work_scale = effect_vec4_0_1_1_1;
    work_color = effect_color_128_vec4;

    if (spell->max_timer > 0) {
        for (i = 0; i < spell->max_timer; i++) {
            effect_particle_params.life = spell->sub_timer;
            effect_particle_params.param_08 = (s32)spell->pos[1];
            effect_particle_params.ctrl = 0U;
            effect_particle_params.fade = spell->sub_timer / 2;

            speed_val = spell->move_speed + (2.0f * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)));
            effect_particle_extra.param_00 = speed_val;
            effect_particle_extra.param_04 = speed_val / -90.0f;
            effect_particle_extra.color[0] = 25.0f;
            effect_particle_extra.color[1] = 54.0f;
            effect_particle_extra.color[2] = 41.0f;
            effect_particle_extra.param_10 = 16.0f;
            effect_particle_extra.param_08 = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.1415927410125732f * 0.015625f;

            work_scale.vec[0] = 0.5f;
            work_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.0f) + 1.5f;
            work_vel[0] = 0.0f;
            work_vel[1] = 3.1415927410125732f - (((f32)i * 6.2831854820251465f) / (f32)spell->max_timer);
            work_vel[2] = 0.0f;
            work_color.vec[0] = 0.0f;
            work_color.vec[1] = 0.0f;
            work_color.vec[2] = 0.0f;

            effect_spawn_particle(0xC, 0x2C, spell->pos, work_vel, work_scale.vec, work_color.vec);
        }
    }
}

void effect_cluster_burst_update(EffectClusterHomingSpell *spell) {
    if (spell->timer < 6U) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        effect_check_spell_hit(spell, 4, 1.0f);
    }

    if (spell->timer == 0xBU) {
        effect_cluster_burst_funcs[rand() % 2](spell, spell->pos);
    }
}

void effect_cluster_burst_flash_a(EffectClusterHomingSpell *spell, f32 *pos) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectClusterHomingVec4 work_scale;
    EffectClusterHomingVec4 work_color;
    s32 i;

    work_scale = effect_vec4_0_1_1_1;
    work_color = effect_color_128_vec4;

    effect_particle_params.life = 0x10;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl = 0U;
    effect_particle_extra.param_04 = 0.09817477f;
    effect_particle_extra.param_08 = 0.09817477f;
    effect_particle_extra.param_0C = 0.09817477f;
    work_scale.vec[0] = 0.5f;
    work_scale.vec[1] = 1.75f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 0.6f);
    menu_spell_get_palette_color(work_color.vec, 0, 0.1f);
    effect_spawn_particle(0x1E, 0x12, pos, spell->rot, work_scale.vec, work_color.vec);

    effect_particle_params.life = 0xA;
    effect_particle_params.fade = 6;
    effect_particle_params.ctrl = 0U;
    effect_particle_extra.color[0] = 64.0f;
    effect_particle_extra.color[1] = 64.0f;
    effect_particle_extra.color[2] = 16.0f;
    work_scale.vec[0] = 0.5f;
    work_scale.vec[1] = 2.0f;
    work_color.vec[0] = 0.0f;
    work_color.vec[1] = 0.0f;
    work_color.vec[2] = 0.0f;
    effect_spawn_particle(0x1E, 0x12, pos, spell->rot, work_scale.vec, work_color.vec);

    i = 1;
    do {
        i--;
        effect_particle_params.life = 0x10;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0U;
        effect_particle_extra.param_04 = 0.09817477f;
        effect_particle_extra.param_08 = 0.09817477f;
        effect_particle_extra.param_0C = 0.09817477f;
        work_scale.vec[0] = 2.0f;
        work_scale.vec[1] = 3.75f;

        work_rot[0] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        work_rot[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        work_rot[2] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);

        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.6f);
        menu_spell_get_palette_color(work_color.vec, 4, 0.1f);
        effect_spawn_particle(0x1F, 0x12, pos, work_rot, work_scale.vec, work_color.vec);
    } while (i >= 0);
}

void effect_cluster_burst_sparks_b(EffectClusterHomingSpell *spell, f32 *pos) {
    EffectClusterHomingVec4 work_scale;
    f32 work_color[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 color_val;
    s32 i;

    work_scale = effect_vec4_0_1_1_1;

    i = (rand() % 3) + 2;
    effect_particle_extra.param_00 = 16.0f;
    effect_particle_params.ctrl = 0U;
    effect_particle_extra.param_04 = 8.0f;
    effect_particle_extra.param_10 = 0.0f;

    do {
        i--;
        color_val = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f) + 64.0f;
        effect_particle_extra.color[0] = color_val;
        effect_particle_extra.color[2] = color_val;
        effect_particle_extra.color[1] = color_val;

        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.0f) + 2.0f;

        pos[0] -= 32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f);
        pos[1] -= 32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f);
        pos[2] -= 32.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f);

        effect_spawn_particle(1, 0x10, pos, spell->rot, work_scale.vec, work_color);
        effect_spawn_particle(0x22, 0x10, pos, spell->rot, work_scale.vec, work_color);
    } while (i != -1);
}

void effect_eruption_burst_update(EffectClusterHomingSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectClusterHomingVec4 work_scale;
    EffectClusterHomingVec4 work_color;
    u32 saved_timer;
    f32 ring_dist;
    f32 ring_angle;
    f32 rand_scale;
    f32 speed_val;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (((spell->timer % 12U) == 0U) && (spell->timer < 0x19U)) {
        effect_particle_extra.color[0] = 64.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.color[2] = 64.0f;
        effect_particle_extra.color[1] = 64.0f;
        effect_particle_params.life = 0x28;
        effect_particle_params.fade = 0x18;
        effect_particle_params.ctrl = 0U;

        work_vel[0] = 1.5707963705062866f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;
        work_scale.vec[0] = spell->move_speed * 1.75f;
        work_scale.vec[1] = spell->move_speed * 12.0f;
        work_color.vec[0] = 64.0f;
        work_color.vec[1] = 64.0f;
        work_color.vec[2] = 64.0f;

        effect_spawn_particle(0x17, 0x12, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    if (spell->timer < 4U) {
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0x12;
        effect_particle_params.ctrl = 0U;
        effect_particle_extra.color[0] = 64.0f;
        effect_particle_extra.color[1] = 64.0f;
        effect_particle_extra.color[2] = 64.0f;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        work_vel[0] = 1.5707963705062866f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;

        i = 3;
        do {
            i--;
            ring_dist = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 250.0f) + 150.0f;
            ring_angle = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
            work_scale.vec[0] = 0.0f;
            work_scale.vec[1] = ((((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.5f) + 0.5f) * 2.0f * spell->move_speed;
            work_color.vec[0] = 64.0f;
            work_color.vec[1] = 64.0f;
            work_color.vec[2] = 64.0f;

            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= (ring_dist * sinf(ring_angle)) * spell->move_speed;
            work_pos[2] -= (ring_dist * cosf(ring_angle)) * spell->move_speed;
            effect_spawn_particle(0x17, 0x12, work_pos, work_vel, work_scale.vec, work_color.vec);
        } while (i >= 0);
    }

    saved_timer = spell->timer;
    if (saved_timer == 0x28U) {
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.color[0] = 48.0f;
        effect_particle_extra.color[2] = 48.0f;
        effect_particle_extra.color[1] = 48.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl = 0U;

        work_vel[0] = 1.5707963705062866f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;
        work_scale.vec[0] = spell->move_speed;
        work_scale.vec[1] = spell->move_speed * 0.0f;
        work_color.vec[0] = 127.0f;
        work_color.vec[1] = 127.0f;
        work_color.vec[2] = 127.0f;
        effect_spawn_particle(0x17, 0x12, spell->pos, work_vel, work_scale.vec, work_color.vec);

        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.color[0] = 16.0f;
        effect_particle_extra.color[2] = 16.0f;
        effect_particle_extra.color[1] = 16.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_params.life = 0x64;
        effect_particle_params.fade = 0x3C;
        effect_particle_params.ctrl = 0U;

        work_vel[0] = 1.5707963705062866f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;
        work_scale.vec[0] = spell->move_speed;
        work_scale.vec[1] = spell->move_speed * 10.0f;
        work_color.vec[0] = 32.0f;
        work_color.vec[1] = 32.0f;
        work_color.vec[2] = 32.0f;
        effect_spawn_particle(0x17, 0x12, spell->pos, work_vel, work_scale.vec, work_color.vec);

        if (spell->timer == saved_timer) {
            effect_particle_params.life = (s32)spell->timer;
            effect_particle_params.fade = 0xF;
            effect_particle_params.ctrl = 0U;
            effect_particle_extra.param_00 = 12.0f;
            effect_particle_extra.param_04 = 2.5f;
            effect_particle_extra.param_08 = 0.0f;
            work_vel[0] = 0.0f;
            work_vel[1] = spell->rot[1];
            work_vel[2] = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0f);
            menu_spell_get_palette_color(work_color.vec, 4, 0.75f);
            effect_spawn_particle(0x23, 0xB, spell->pos, work_vel, work_scale.vec, work_color.vec);
        }
    }

    if (spell->timer >= 0x24U) {
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0U;
        effect_particle_params.param_0C = (s32)spell->pos[1];
        effect_particle_params.param_08 = 0;

        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
        menu_spell_get_palette_color(work_color.vec, 3, 0.5f);

        i = 5;
        do {
            i--;
            effect_particle_extra.param_00 = ((((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 7.0f) + 5.0f) * spell->move_speed;
            work_vel[0] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.3926991f) + 0.7853982f;
            work_vel[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);

            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= (sinf(work_vel[1]) * 25.0f) * spell->move_speed;
            work_pos[2] -= (cosf(work_vel[1]) * 25.0f) * spell->move_speed;
            work_color.vec[3] = 96.0f;

            rand_scale = ((2.0f * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))) + 1.0f) * spell->move_speed;
            work_scale.vec[0] = rand_scale;
            work_scale.vec[1] = rand_scale;
            work_scale.vec[2] = rand_scale;
            effect_particle_extra.param_10 = rand_scale / (f32)effect_particle_params.life;

            effect_spawn_particle(0x22, 0x20, work_pos, work_vel, work_scale.vec, work_color.vec);
        } while (i >= 0);

        effect_particle_params.param_08 = (s32)spell->pos[1];
        effect_particle_params.life = 0x28;
        effect_particle_params.ctrl = 0xAU;
        effect_particle_params.fade = 0x14;

        i = 5;
        do {
            i--;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_10 = 25.0f;
            speed_val = ((((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 7.0f) + 8.0f) * spell->move_speed;
            effect_particle_extra.param_00 = speed_val;
            effect_particle_extra.param_04 = -speed_val / 30.0f;

            work_scale.vec[0] = spell->move_speed;
            work_scale.vec[1] = ((((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 8.0f) + 5.0f) * spell->move_speed;
            work_vel[0] = 0.0f;
            work_vel[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
            work_vel[2] = 0.0f;

            menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.02f);
            menu_spell_get_palette_color(work_color.vec, 3, 1.0f);
            effect_spawn_particle(0xC, 0x2C, spell->pos, work_vel, work_scale.vec, work_color.vec);
        } while (i >= 0);
    }
}
