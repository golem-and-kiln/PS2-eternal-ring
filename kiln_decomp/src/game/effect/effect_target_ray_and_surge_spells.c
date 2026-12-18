/* Target-lock ray seeker/burst, ground surge emitter, and delayed chain-spawn spell handlers. */
#include "common.h"
#include "effect/effect_target_ray_and_surge_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_target_ray_seek_update(EffectTargetRaySpell *spell) {
    f32 target_pos[4];
    EffectTargetRayVec4 work_scale;
    EffectTargetRayVec4 work_color;
    f32 target_dist;
    f32 actual_dist;
    s32 attempt;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;
    target_pos[0] = effect_scale_one_vec4.vec[0];
    target_pos[1] = effect_scale_one_vec4.vec[1];
    target_pos[2] = effect_scale_one_vec4.vec[2];
    target_pos[3] = effect_scale_one_vec4.vec[3];

    attempt = 0;
    do {
        spell->target = effect_find_nearest_target(&target_dist);
        sound_ops_a_play_se_3d(0x1FC, 0x3C006C, spell->pos, 2560.0f);
        ring_cast_f_place_target_b(spell, target_pos, target_dist);
        actual_dist = Vec_Distance3D(spell->pos, target_pos);
        effect_particle_extra.param_00 = actual_dist;
        if (actual_dist < 30.0f) {
            return;
        }

        effect_particle_params.ctrl.raw = 0U;
        attempt++;
        effect_particle_params.ctrl.bytes[3] |= 0x91U;
        effect_particle_extra.param_04 = target_pos[0];
        effect_particle_extra.param_08 = target_pos[1];
        effect_particle_extra.param_0C = target_pos[2];
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.param_08 = 1;
        effect_particle_params.param_10 = 1;
        effect_particle_params.param_14 = 0x4B;
        effect_particle_params.param_18 = 0;
        work_scale.vec[0] = 3.0f;
        work_scale.vec[1] = 3.0f;
        work_scale.vec[2] = 2.5f;
        menu_spell_get_palette_color(work_color.vec, 9, 1.0f);
        effect_spawn_particle(0xB, 0x32, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    } while (attempt <= 0);

    if (target_dist <= 1024.0f) {
        spell->timer = 2U;
        spell->state = 1;
    }
}

void effect_target_ray_burst_update(EffectTargetRaySpell *spell) {
    f32 ring_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectTargetRayVec4 work_scale;
    EffectTargetRayVec4 work_color;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    effect_w29_b_copy_target_pos(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (effect_check_spell_hit(spell, 2, 1.0f) == 0x100) {
        spell->timer = 1U;
        return;
    }

    sound_ops_a_play_se_3d(0x1FD, 0x3C006C, spell->pos, 2560.0f);

    effect_particle_params.life = 0x10;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 9, 0.5f);
    menu_spell_get_palette_color(work_color.vec, 9, 1.0f);

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 10.0f;
    for (i = 0; i < 4; i++) {
        ring_rot[0] = 0.0f;
        ring_rot[1] = ((f32)i * 3.1415927410125732f) * 0.25f;
        ring_rot[2] = 0.0f;
        effect_spawn_particle(0x17, 0x12, spell->pos, ring_rot, work_scale.vec, work_color.vec);
    }

    for (i = 0; i < 4; i++) {
        if (i != 2) {
            ring_rot[0] = ((f32)i * 3.1415927410125732f) * 0.25f;
            ring_rot[1] = 0.0f;
            ring_rot[2] = 0.0f;
            effect_spawn_particle(0x17, 0x12, spell->pos, ring_rot, work_scale.vec, work_color.vec);
        }
    }

    for (i = 1; i < 4; i++) {
        if (i != 2) {
            ring_rot[0] = ((f32)i * 3.1415927410125732f) * 0.25f;
            ring_rot[1] = 1.5707963705062866f;
            ring_rot[2] = 0.0f;
            effect_spawn_particle(0x17, 0x12, spell->pos, ring_rot, work_scale.vec, work_color.vec);
        }
    }

    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0x37;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 9, 0.5f);
    menu_spell_get_palette_color(work_color.vec, 9, 1.5f);

    ring_rot[0] = 0.0f;
    ring_rot[1] = 0.0f;
    ring_rot[2] = 0.0f;
    work_scale.vec[0] = 10.0f;
    work_scale.vec[1] = 10.0f;
    effect_spawn_particle(0x22, 0x10, spell->pos, ring_rot, work_scale.vec, work_color.vec);

    effect_particle_params.life = 0x18;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl.raw = 0U;
    work_scale.vec[0] = 1.0f;
    for (i = 0x1F; i >= 0; i--) {
        effect_particle_extra.param_04 = 0.2f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.0f) + 6.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 5, 1.0f);
        menu_spell_get_palette_color(work_color.vec, 5, 0.5f);

        ring_rot[0] = 1.5707963705062866f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.1415927410125732f);
        ring_rot[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        ring_rot[2] = 0.0f;
        work_scale.vec[1] = (2.0f * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))) + 1.0f;
        effect_spawn_particle(2, 0x14, spell->pos, ring_rot, work_scale.vec, work_color.vec);
    }
}

void effect_ground_surge_spell_update(EffectTargetRaySpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectTargetRayVec4 work_scale;
    EffectTargetRayVec4 work_color;
    f32 scale_val;
    f32 life_val;
    f32 color_step;
    s32 table_idx;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (effect_spell_move_ground_fn(spell) == 1U) {
        spell->timer = 1U;
        return;
    }

    effect_check_spell_hit(spell, 2, 0.9f);

    if ((game_frame_counter % 12U) == 0U) {
        sound_ops_a_play_se_3d(0x20D, 0x440050, spell->pos, 2560.0f);

        effect_particle_extra.param_00 = 0.3333333432674408f;
        effect_particle_params.life = 0x18;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = 0.0f;
        menu_spell_get_palette_color(work_color.vec, 0, 1.5f);
        work_scale.vec[0] = 0.35f;
        work_scale.vec[1] = 0.0f;
        work_scale.vec[2] = 0.35f;
        effect_spawn_particle(0x3A, 0x1F, spell->pos, work_rot, work_scale.vec, work_color.vec);

        effect_particle_params.life = 0x18;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_00 = 0.25f;
        effect_particle_extra.param_04 = 0.0f;
        menu_spell_get_palette_color(work_color.vec, 8, 1.5f);
        work_scale.vec[0] = 0.45f;
        work_scale.vec[1] = 0.0f;
        work_scale.vec[2] = 0.45f;
        effect_spawn_particle(0x3A, 0x1F, spell->pos, work_rot, work_scale.vec, work_color.vec);

        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 8;
        effect_particle_params.param_0C = 0xF423F;
        effect_particle_params.param_08 = 0;
        for (i = 3; i >= 0; i--) {
            effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 4.0f) + 6.0f;
            work_rot[0] = 1.2f;
            work_rot[2] = 0.0f;
            work_rot[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);

            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= sinf(work_rot[1]) * 32.0f;
            work_pos[2] -= cosf(work_rot[1]) * 32.0f;

            scale_val = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) + 1.0f;
            life_val = (f32)effect_particle_params.life;
            color_step = 128.0f / life_val;
            work_color.vec[0] = 128.0f;
            work_color.vec[1] = 128.0f;
            work_color.vec[2] = 128.0f;
            effect_particle_extra.color[0] = 0.0f;
            effect_particle_extra.color[1] = color_step;
            effect_particle_extra.color[2] = color_step;
            effect_particle_extra.param_10 = scale_val / life_val;
            work_scale.vec[0] = scale_val;
            work_scale.vec[1] = scale_val;
            work_scale.vec[2] = scale_val;
            effect_spawn_particle(0x56, 0x20, work_pos, work_rot, work_scale.vec, work_color.vec);
        }

        effect_particle_extra.param_08 = 0.0f;
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = -0.1f;
        work_rot[0] = 1.5707963705062866f;
        work_rot[1] = 0.0f;
        work_rot[2] = 0.0f;
        for (i = 7; i >= 0; i--) {
            table_idx = rand() % 0x1000;
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= sin_cos_table[table_idx] * 32.0f;
            work_pos[2] -= sin_cos_table[table_idx + 0x400] * 32.0f;

            effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 8.0f) + 12.0f;
            scale_val = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) + 1.0f;
            life_val = (f32)effect_particle_params.life;
            color_step = 128.0f / life_val;
            work_color.vec[0] = 128.0f;
            work_color.vec[1] = 128.0f;
            work_color.vec[2] = 128.0f;
            effect_particle_extra.color[0] = 0.0f;
            effect_particle_extra.color[1] = color_step;
            effect_particle_extra.color[2] = color_step;
            effect_particle_extra.param_10 = scale_val / life_val;
            work_scale.vec[0] = scale_val;
            work_scale.vec[1] = scale_val;
            work_scale.vec[2] = scale_val;
            effect_spawn_particle(2, 0x20, work_pos, work_rot, work_scale.vec, work_color.vec);
        }

        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl.raw = 0U;
        work_scale.vec[1] = 3.0f;
        work_rot[0] = 1.5707963705062866f;
        work_scale.vec[0] = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        work_rot[2] = 0.0f;
        work_rot[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(work_color.vec, 4, 0.3f);
        effect_spawn_particle(0x3B, 0x12, spell->pos, work_rot, work_scale.vec, work_color.vec);
    }

    if ((game_frame_counter & 0x1FU) == 0U) {
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_params.life = 0x40;
        effect_particle_params.ctrl.bytes[2] = 4U;
        effect_particle_params.fade = 0xC;
        effect_particle_extra.color[0] = 32.0f;
        effect_particle_extra.color[1] = 32.0f;
        effect_particle_extra.color[2] = 32.0f;
        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 8.0f;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 0.0f;
        work_color.vec[2] = 0.0f;

        Vector_Copy(work_pos, spell->pos);
        work_pos[0] -= 128.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 256.0f);
        work_pos[1] -= (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 64.0f) + 128.0f;
        work_pos[2] -= 128.0f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 256.0f);
        menu_spell_get_palette_color(work_color.vec, 4, 0.0f);
        effect_spawn_particle(0xC, 0x10, work_pos, spell->rot, work_scale.vec, work_color.vec);
    }
}

void effect_delayed_chain_spawn_update(EffectTargetRaySpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 3;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }

    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0x4B1;
        spell->timer = 0x4B1U;
    }
}
