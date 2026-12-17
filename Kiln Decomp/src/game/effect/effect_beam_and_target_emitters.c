/* Blast, beam, target-orb seeking/burst, and ground-trail spell particle emitters. */
#include "common.h"
#include "effect/effect_beam_and_target_emitters.h"
#include <math.h>
#include <stdlib.h>

static f32 effect_wrap_angle_pi(f32 angle) {
    if (3.1415927410125732f < angle) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

void effect_blast_emitter_update(EffectBeamTargetSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBeamTargetVec4 work_scale;
    EffectBeamTargetVec4 work_color;
    f32 scale_val;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    for (i = 1; i >= 0; i--) {
        effect_particle_params.life = 0x42;
        effect_particle_params.fade = 0x16;
        effect_particle_params.param_0C = 0xF423F;
        effect_particle_params.param_08 = 0;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 5.0f) + 5.0f;

        work_vel[0] = (-spell->rot[0] - 0.7853982f) + (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.5707963705062866f);
        work_vel[1] = ((spell->rot[1] + 3.1415927410125732f) - 0.7853982f) + (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.5707963705062866f);
        work_vel[0] = effect_wrap_angle_pi(work_vel[0]);
        work_vel[1] = effect_wrap_angle_pi(work_vel[1]);

        menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.02f);
        menu_spell_get_palette_color(work_color.vec, 3, 1.5f);
        work_color.vec[3] = 64.0f;

        scale_val = (2.0f * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))) + 1.0f;
        work_scale.vec[0] = scale_val;
        work_scale.vec[1] = scale_val;
        work_scale.vec[2] = scale_val;
        effect_particle_extra.param_10 = scale_val / (f32)effect_particle_params.life;
        effect_spawn_particle(0xA, 0x20, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    for (i = 1; i >= 0; i--) {
        effect_particle_params.life = 0x21;
        effect_particle_params.fade = 0xB;
        effect_particle_params.param_0C = 0xF423F;
        effect_particle_params.ctrl.raw = 0x100U;
        effect_particle_params.param_08 = 0;
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 10.0f) + 20.0f;

        work_vel[0] = (spell->rot[0] - 0.3926991f) + (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.7853982f);
        work_vel[1] = (spell->rot[1] - 0.3926991f) + (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.7853982f);
        work_vel[0] = effect_wrap_angle_pi(work_vel[0]);
        work_vel[1] = effect_wrap_angle_pi(work_vel[1]);

        work_color.vec[3] = 96.0f;
        work_scale.vec[0] = 3.0f;
        work_scale.vec[1] = 3.0f;
        effect_particle_extra.param_10 = work_scale.vec[0] / (f32)effect_particle_params.life;
        work_scale.vec[2] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) + 0.5f;
        menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.01f);
        menu_spell_get_palette_color(work_color.vec, 3, 0.5f);
        effect_spawn_particle(0xE, 0x21, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }
}

void effect_beam_emitter_update(EffectBeamTargetSpell *spell) {
    f32 target_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBeamTargetVec4 work_scale;
    EffectBeamTargetVec4 work_color;
    EffectBeamTargetOwnerSlot *owner_slot;
    ActiveActorSlot *target_slot;
    f32 *src_pos;
    u32 mode;

    mode = (spell->flags & 0x300U) >> 8;
    target_slot = spell->target;
    src_pos = NULL;

    if (mode == 1U) {
        if (target_slot == NULL) {
            return;
        }
        src_pos = target_slot->actor->position;
    } else if (mode == 2U) {
        owner_slot = spell->owner;
        if ((owner_slot == NULL) || ((owner_slot->status_flags & 0x80U) != 0U)) {
            return;
        }
        src_pos = owner_slot->target_pos;
        if (src_pos == NULL) {
            return;
        }
    }

    if (src_pos != NULL) {
        Vector_Copy(target_pos, src_pos);
        effect_particle_extra.param_00 = Vec_Distance3D(target_pos, spell->pos);
        effect_particle_extra.param_04 = target_pos[0];
        effect_particle_extra.param_08 = target_pos[1];
        effect_particle_extra.param_0C = target_pos[2];
    }

    work_scale = effect_vec4_0_1_1_1;
    work_color = effect_color_gold_128_vec4;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 1;
    effect_particle_extra.color[1] = 2.25f;
    effect_particle_params.param_08 = 2;
    effect_particle_params.ctrl.bytes[3] = 0U;
    work_scale.vec[0] = 1.0f;
    work_scale.vec[1] = 1.0f;
    work_scale.vec[2] = 2.25f;
    effect_particle_params.fade = 0;
    effect_spawn_particle(0xB, 0x2B, spell->pos, spell->rot, work_scale.vec, work_color.vec);
}

void effect_target_orb_seek_update(EffectBeamTargetSpell *spell) {
    f32 target_pos[4];
    EffectBeamTargetVec4 work_scale;
    EffectBeamTargetVec4 work_color;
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
        ring_cast_f_place_target_a(spell, target_pos, target_dist);
        actual_dist = Vec_Distance3D(spell->pos, target_pos);
        effect_particle_extra.param_00 = actual_dist;
        if (actual_dist < 30.0f) {
            return;
        }

        effect_particle_params.ctrl.raw = 0U;
        attempt++;
        effect_particle_params.ctrl.bytes[3] |= 0x81U;
        effect_particle_extra.param_04 = target_pos[0];
        effect_particle_extra.param_08 = target_pos[1];
        effect_particle_extra.param_0C = target_pos[2];
        effect_particle_params.life = 1;
        effect_particle_params.param_08 = 2;
        effect_particle_params.fade = 0;
        effect_particle_params.param_10 = 1;
        effect_particle_params.param_14 = 0x4B;
        effect_particle_params.param_18 = 0;
        work_scale.vec[0] = 3.0f;
        work_scale.vec[1] = 3.0f;
        work_scale.vec[2] = 2.5f;
        menu_spell_get_palette_color(work_color.vec, 8, 1.0f);
        effect_spawn_particle(0xB, 0x32, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    } while (attempt <= 0);

    if (target_dist <= 1024.0f) {
        spell->timer = 2U;
        spell->state = 1;
    }
}

void effect_target_orb_burst_update(EffectBeamTargetSpell *spell) {
    f32 ring_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBeamTargetVec4 work_scale;
    EffectBeamTargetVec4 work_color;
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
    menu_spell_get_palette_color(effect_particle_extra.color, 8, 0.5f);
    menu_spell_get_palette_color(work_color.vec, 8, 1.0f);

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
    menu_spell_get_palette_color(effect_particle_extra.color, 8, 0.5f);
    menu_spell_get_palette_color(work_color.vec, 8, 1.5f);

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
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        menu_spell_get_palette_color(work_color.vec, 4, 0.5f);

        ring_rot[0] = 1.5707963705062866f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.1415927410125732f);
        ring_rot[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        ring_rot[2] = 0.0f;
        work_scale.vec[1] = (2.0f * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))) + 1.0f;
        effect_spawn_particle(2, 0x14, spell->pos, ring_rot, work_scale.vec, work_color.vec);
    }
}

void effect_ground_trail_emitter_update(EffectBeamTargetSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBeamTargetVec4 work_scale;
    EffectBeamTargetVec4 work_color;
    f32 lateral_offset;
    f32 jitter;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if ((game_frame_counter % spell->max_timer) < spell->sub_timer) {
        effect_particle_params.param_0C = spell->state;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.0f) + 1.0f;
        Vector_Copy(work_pos, spell->pos);

        lateral_offset = (spell->spread * 0.5f) - (spell->spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)));
        work_pos[0] -= lateral_offset * sinf(spell->rot[1] + 1.5707963705062866f);
        work_pos[2] -= lateral_offset * cosf(spell->rot[1] + 1.5707963705062866f);
        work_rot[0] = 0.0f;
        work_rot[1] = spell->rot[1];
        work_rot[2] = 0.0f;

        work_scale.vec[0] = 4.0f;
        work_scale.vec[1] = 0.0f;
        work_scale.vec[2] = 4.0f;
        work_color.vec[0] = 16.0f;
        work_color.vec[1] = 16.0f;
        work_color.vec[2] = 16.0f;
        work_color.vec[3] = 96.0f;

        jitter = wind_spell_jitter_table[game_frame_counter & 0xFFU];
        if ((game_frame_counter & 1U) != 0U) {
            effect_particle_extra.color[0] = 112.0f;
            effect_particle_extra.color[1] = (jitter * 16.0f) + 112.0f;
            effect_particle_extra.color[2] = (jitter * 32.0f) + 96.0f;
        } else {
            effect_particle_extra.color[0] = 56.0f;
            effect_particle_extra.color[1] = (jitter * 8.0f) + 48.0f;
            effect_particle_extra.color[2] = (jitter * 32.0f) + 32.0f;
        }

        effect_spawn_particle(9, 0x1D, work_pos, work_rot, work_scale.vec, work_color.vec);
    }
}
