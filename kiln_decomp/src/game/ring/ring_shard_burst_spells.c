/* Ring burst trail emitters and shard burst spell state handlers. */
#include "common.h"
#include "ring/ring_shard_burst_spells.h"
#include <stdlib.h>

#define RING_SHARD_RAND_SCALE (1.0f / 65536.0f)

static f32 ring_shard_wrap_angle(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle -= -6.2831854820251465f;
    }
    return angle;
}

static s32 ring_shard_get_floor_limit(f32 *pos) {
    f32 floor_y;

    if (effect_w29_b_check_floor(pos, &floor_y) != 0) {
        return (s32)floor_y;
    }
    return 0xF423F;
}

void ring_burst_trail_update(RingShardBurstSpell *spell) {
    f32 trail_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 spawn_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingShardBurstVec4 scale;
    RingShardBurstVec4 color;
    f32 yaw;
    f32 particle_size;
    f32 glitter_scale;
    s32 i;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    scale.vec[2] = 1.0f;
    scale.vec[1] = 1.0f;
    scale.vec[0] = 1.0f;
    color.vec[2] = 128.0f;
    color.vec[1] = 128.0f;
    color.vec[0] = 128.0f;
    effect_spawn_particle(0x27, 0xA, spell->pos, spell->rot, scale.vec, color.vec);

    if (spell->timer == 0x3CU) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F6, 0x640040, spell->pos, 2560.0f);
        for (i = 0; i < 16; i++) {
            effect_particle_params.life = 0x30;
            effect_particle_params.param_0C = 0xF423F;
            effect_particle_params.fade = 0x10;
            effect_particle_params.param_08 = 0;
            effect_particle_params.ctrl.raw = 0;
            effect_particle_extra.color[2] = 2.5f;
            effect_particle_extra.param_10 = 0.02f;
            effect_particle_extra.color[1] = 2.5f;
            effect_particle_extra.color[0] = 2.5f;
            effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 5.0f) + 5.0f;
            Vector_Copy(spawn_rot, spell->rot);
            spawn_rot[0] = (-spell->rot[0] + 0.7853982f) - (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 1.5707963705062866f);
            yaw = (spell->rot[1] + 3.1415927410125732f + 0.7853982f) - (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 1.5707963705062866f);
            spawn_rot[1] = ring_shard_wrap_angle(yaw);
            scale.vec[2] = 1.0f;
            scale.vec[1] = 1.0f;
            scale.vec[0] = 1.0f;
            color.vec[2] = 128.0f;
            color.vec[1] = 128.0f;
            color.vec[0] = 128.0f;
            effect_spawn_particle(0xF, 0x20, spell->pos, spawn_rot, scale.vec, color.vec);
        }
    }

    if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        sound_ops_a_play_se_3d(0x1F8, 0x3C006C, spell->pos, 2560.0f);
        for (i = 0; i < 6; i++) {
            effect_particle_params.life = 0x30;
            effect_particle_params.fade = 0x10;
            effect_particle_params.param_08 = 0;
            effect_particle_params.ctrl.raw = 0;
            effect_particle_params.param_0C = ring_shard_get_floor_limit(spell->pos);
            effect_particle_extra.color[2] = 2.5f;
            effect_particle_extra.color[1] = 2.5f;
            effect_particle_extra.color[0] = 2.5f;
            effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 3.0f) + 3.0f;
            Vector_Copy(spawn_rot, spell->rot);
            spawn_rot[0] = 0.0f;
            yaw = (spell->rot[1] + 3.1415927410125732f + 0.7853982f) - (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 1.5707963705062866f);
            spawn_rot[1] = ring_shard_wrap_angle(yaw);
            particle_size = (f32)(((f64)((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 0.25) + 0.25);
            scale.vec[2] = particle_size;
            scale.vec[1] = particle_size;
            scale.vec[0] = particle_size;
            color.vec[2] = 128.0f;
            color.vec[1] = 128.0f;
            color.vec[0] = 128.0f;
            effect_particle_extra.param_10 = particle_size / 48.0f;
            effect_spawn_particle(0x28, 0x21, spell->pos, spawn_rot, scale.vec, color.vec);
        }
    }

    if ((game_frame_counter & 3U) == 0U) {
        effect_particle_params.life = 0x10;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl.raw = 0;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 128.0f;
        effect_particle_extra.color[2] = 128.0f;
        Vector_Copy(trail_pos, spell->pos);
        trail_pos[0] += 32.0f - (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 64.0f);
        trail_pos[1] += 32.0f - (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 64.0f);
        trail_pos[2] += 32.0f - (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 64.0f);
        glitter_scale = (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 0.5f) + 0.15f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = glitter_scale;
        scale.vec[2] = glitter_scale;
        color.vec[0] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[2] = 0.0f;
        effect_spawn_particle(0x21, 0x10, trail_pos, spawn_rot, scale.vec, color.vec);
    }
}

void ring_shard_burst_charge_state(RingShardBurstSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 1;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }

    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1FB, 0x2D006C, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0xB5;
        spell->timer = 0xB5U;
    }
}

void ring_shard_burst_fly_state(RingShardBurstSpell *spell) {
    RingShardBurstVec4 scale;
    RingShardBurstVec4 color;
    s32 hit_result;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit_result = effect_check_spell_hit(spell, 2, 0.0f);

    switch (hit_result) {
    case 0:
        effect_particle_params.ctrl.raw = 0;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl.bits.attr_flag_bit4 = 1;
        effect_spawn_particle(0x5E, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
        if ((spell->timer & 7U) == 0U) {
            effect_particle_params.life = 0x10;
            effect_particle_params.fade = 4;
            effect_particle_params.ctrl.raw = 0;
            effect_particle_extra.param_0C = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_04 = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
            menu_spell_get_palette_color(color.vec, 4, 0.0f);
            scale.vec[0] = 2.0f;
            effect_spawn_particle(0x5F, 0x12, spell->pos, spell->rot, scale.vec, color.vec);
        }
        break;

    case 1:
    case 0x200:
        spell->active_flag = 0;
        if ((ui_menu_effect_check_target_flag80(spell) == 0U) &&
            (ui_menu_effect_has_active_sibling(spell) == 0)) {
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
            spell->state = 2;
            spell->timer = 0x385U;
        } else {
            spell->state = 4;
            spell->timer = 2U;
        }
        break;

    case 0x100:
        spell->state = 4;
        spell->timer = 2U;
        break;
    }
}

void ring_shard_burst_detonate_state(RingShardBurstSpell *spell) {
    RingShardBurstParticleTypes shard_types;
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 spawn_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingShardBurstScaleWork scale_work;
    RingShardBurstVec4 color;
    RingShardBurstTargetSlot *target;
    RingShardBurstTargetActor *actor;
    f32 yaw;
    f32 offset_scale;
    s32 angle_idx;
    s32 step;
    s32 i;

    step = (spell->timer >= 0x348U) ? (s32)(spell->timer - 0x348U) : 0;
    shard_types = ring_shard_particle_types;
    target = spell->target;
    scale_work.vec4 = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    if (ui_menu_effect_probe_bounds(spell, &scale_work.bounds) != 0) {
        spell->timer = 1U;
        return;
    }

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.bits.attr_flag_bit4 = 1;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);

    for (i = 0; i < 8; i++) {
        ui_menu_effect_calc_radial_offset(i, step, spawn_pos);
        Vector_Add(spawn_pos, spawn_pos, spell->pos);
        effect_spawn_particle(shard_types.types[i], 0xA, spawn_pos, spawn_rot, scale_work.vec4.vec, color.vec);
    }

    if ((spell->timer == 0x348U) && (target != NULL)) {
        effect_particle_params.life = (rand() % 35) + 0x2D;
        effect_particle_params.fade = 0x23;
        effect_particle_params.ctrl.raw = 0;
        effect_particle_extra.param_10 = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color.vec, 4, 1.5f);
        scale_work.vec4.vec[0] = 0.0f;
        scale_work.vec4.vec[1] = (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 4.0f) + 2.0f;
        spawn_rot[0] = 0.0f;

        for (i = 0; i < 8; i++) {
            spawn_rot[2] = 0.0f;
            yaw = (((f32)(rand() & 0xFFFF) * RING_SHARD_RAND_SCALE) * 6.2831854820251465f) + (-3.1415927410125732f);
            spawn_rot[1] = yaw;
            angle_idx = (s32)((yaw * 4096.0f) / 6.2831854820251465f) & 0xFFF;
            Vector_Copy(spawn_pos, spell->pos);
            actor = target->actor;
            offset_scale = actor->radius * 1.5f;
            spawn_pos[0] -= offset_scale * sin_cos_table[angle_idx];
            spawn_pos[2] -= offset_scale * sin_cos_table[angle_idx + 0x400];
            effect_spawn_particle(0xC, 0x10, spawn_pos, spawn_rot, scale_work.vec4.vec, color.vec);
        }

        sound_ops_a_play_se_3d(0x20C, 0x3C0080, spell->pos, 2560.0f);
    }

    if ((effect_w33_c_follow_target_center(spell) != 0) || (spell->timer == 1U)) {
        spell->timer = 2U;
        spell->state = 3;
        spell->active_flag = 0;
    }
}

void ring_shard_burst_shatter_state(RingShardBurstSpell *spell) {
    RingShardBurstParticleTypes shard_types;
    f32 spawn_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingShardBurstScaleWork scale_work;
    RingShardBurstVec4 color;
    s32 row;
    s32 col;
    s32 i;

    shard_types = ring_shard_particle_types;
    scale_work.vec4 = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    if (ui_menu_effect_probe_bounds(spell, &scale_work.bounds) != 0) {
        return;
    }

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 1;
    effect_particle_params.param_08 = 0;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.param_0C = ring_shard_get_floor_limit(spell->pos);
    effect_particle_extra.color[0] = -4.0f;
    effect_particle_extra.param_00 = 10.0f;
    effect_particle_extra.param_10 = 0.0f;
    effect_particle_extra.color[2] = -4.0f;
    effect_particle_extra.color[1] = -4.0f;

    for (i = 0; i < 8; i++) {
        row = i / 4;
        col = i % 4;
        spawn_rot[0] = ((f32)row * 1.5707963705062866f) + (-0.7853982f);
        spawn_rot[1] = ((f32)col * 1.5707963705062866f) + (-2.356194496154785f);
        effect_spawn_particle(shard_types.types[i], 0x21, spell->pos, spawn_rot, scale_work.vec4.vec, color.vec);
    }
}
