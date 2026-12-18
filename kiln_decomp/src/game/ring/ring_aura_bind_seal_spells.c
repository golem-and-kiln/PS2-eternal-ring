/* Ring wave burst, aura orb ring, and bind/seal spell state handlers. */
#include "common.h"
#include "ring/ring_aura_bind_seal_spells.h"
#include <stdlib.h>

#define RING_RAND_UNIT_SCALE (1.0f / 65536.0f)

static void ring_spell_check_hit_and_play_se(RingAuraBindSealSpell *spell, s32 param, f32 scale, s32 se_packed) {
    s32 hit_result;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    hit_result = effect_check_spell_hit(spell, param, scale);
    switch (hit_result) {
    case 0x001:
    case 0x200:
        sound_ops_a_play_se_3d(0x1F5, se_packed, spell->pos, 2560.0f);
        break;
    default:
        break;
    }
}

void ring_wave_spell_burst(RingAuraBindSealSpell *spell) {
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingAuraBindSealVec4 scale;
    RingAuraBindSealVec4 color;
    f32 spark_scale;
    f32 speed;
    s32 i;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 2, 1.0f);
    sound_ops_a_play_se_3d(0x208, 0x370040, spell->pos, 2560.0f);

    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[1] = 96.0f;
    effect_particle_extra.color[2] = 96.0f;
    color.vec[0] = 192.0f;
    color.vec[1] = 144.0f;
    color.vec[2] = 144.0f;

    for (i = 0; i < 0x10; i++) {
        spark_scale = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * 0.25f) + 0.1f;
        scale.vec[0] = spark_scale;
        scale.vec[1] = spark_scale;
        scale.vec[2] = spark_scale;

        vel[2] = (f32)i * TWO_PI * 0.0625f;
        speed = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * 6.0f) + 2.0f;
        effect_particle_extra.param_00 = speed;
        effect_particle_extra.param_04 = (speed * -0.25f) / (f32)effect_particle_params.life;
        effect_spawn_particle(0x25, 0xC, spell->pos, vel, scale.vec, color.vec);
    }

    effect_particle_extra.param_10 = 0.0f;
    effect_particle_params.life = 8;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 160.0f;
    effect_particle_extra.color[1] = 176.0f;
    effect_particle_extra.color[2] = 192.0f;
    vel[0] = 0.0f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    vel[3] = 1.0f;
    scale.vec[0] = 0.0f;
    scale.vec[1] = 2.5f;
    color.vec[0] = 64.0f;
    color.vec[1] = 64.0f;
    color.vec[2] = 96.0f;
    effect_spawn_particle(0x17, 0x10, spell->pos, vel, scale.vec, color.vec);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 4.0f;
    effect_spawn_particle(0x22, 0x10, spell->pos, vel, scale.vec, color.vec);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 3.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, vel, scale.vec, color.vec);
}

void ring_act_aura_update(RingAuraBindSealSpell *spell) {
    f32 angle;
    s32 i;

    for (i = 0; i < 6; i++) {
        angle = (PI - ((f32)(u8)player_render_work.aura_timer * TWO_PI * 0.00390625f)) +
                (((f32)i / 6.0f) * TWO_PI);
        if (angle > PI) {
            angle -= TWO_PI;
        } else if (angle < -PI) {
            angle += TWO_PI;
        }
        ring_act_aura_spawn_orb(spell, angle, 1.0f);
    }

    if (player_render_work.aura_timer > 0) {
        spell->timer = 2;
    }
}

void ring_act_aura_spawn_orb(RingAuraBindSealSpell *spell, f32 angle, f32 alpha_scale) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingAuraBindSealVec4 scale;
    f32 color[4];
    s32 table_idx;

    (void)spell;
    table_idx = (s32)((angle * 4096.0f) / TWO_PI) & 0xFFF;
    scale = ring_aura_orb_scale_vec4;

    spawn_pos[0] = game_camera.pos[0] - (sin_cos_table[table_idx] * 96.0f);
    spawn_pos[1] = player_render_work.eye_height_offset - (player_render_work.height * 0.5f);
    spawn_pos[2] = game_camera.pos[2] - (sin_cos_table[table_idx + 0x400] * 96.0f);
    vel[1] = angle;

    color[0] = 32.0f;
    color[1] = 32.0f;
    color[2] = 32.0f;
    color[3] = alpha_scale * 128.0f;

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_spawn_particle(0x8C, 0xA, spawn_pos, vel, scale.vec, color);
}

void ring_act_bind_init(RingAuraBindSealSpell *spell) {
    f32 dist;
    void *target_actor;

    if (menu_spell_find_matching_slot(spell) != NULL ||
        (target_actor = effect_find_nearest_target(&dist)) == NULL ||
        dist > 2048.0f ||
        (spell->target_actor = target_actor, ring_cast_a_snap_to_target_center(spell) != 0)) {
        spell->state = 3;
        spell->timer = 0x40;
        return;
    }

    spell->state = 0;
    spell->active_flag = 1;
    spell->timer = 0x5A;
    effect_w29_b_max_actor_mark(target_actor, 0x120);
}

void ring_act_bind_charge(RingAuraBindSealSpell *spell) {
    if (spell->timer >= 0x1FU) {
        ring_flank_emit_wing_particles(spell);
    } else if (spell->timer == 0x1EU) {
        ring_flank_spawn_crests(spell);
        ring_act_hide_target(spell);
        ring_act_release_target(spell);
    }

    if (spell->timer == 1U) {
        spell->state = 1;
        spell->timer = 0xC7U;
    }
}

void ring_act_bind_active(RingAuraBindSealSpell *spell) {
    ring_act_release_target(spell);

    if (spell->timer == 0x38U || spell->timer == 0x62U || spell->timer == 0x94U) {
        ring_shockwave_spawn_pulse_burst(spell);
        ring_spell_check_hit_and_play_se(spell, 2, 0.2f, 0x3C006C);
        menu_spell_clear_extra(spell);
    }

    if (spell->timer == 0xCU) {
        ring_shockwave_spawn_final_burst(spell);
        ring_spell_check_hit_and_play_se(spell, 4, 0.4f, 0x3C006C);
        menu_spell_clear_extra(spell);
    }

    if (spell->timer < 0x11U) {
        if (spell->timer == 0x10U) {
            sound_ops_a_play_se_3d(0x1FA, 0x3C006C, spell->pos, 2560.0f);
        }
        ring_burst_fx_spawn_charge_sparks(spell);
    }

    if (spell->timer == 1U) {
        spell->state = 2;
        spell->timer = 0x1EU;
    }
}

void ring_act_seal_charge(RingAuraBindSealSpell *spell) {
    ring_burst_fx_spawn_expanding_wings(spell, spell->timer);
    if (spell->timer < 2U) {
        spell->state = 1;
        spell->timer = 0x9CU;
        ring_burst_fx_spawn_radial_explosion(spell);
        ring_spell_check_hit_and_play_se(spell, 2, 0.75f, 0x480080);
    }
}

void ring_act_seal_active(RingAuraBindSealSpell *spell) {
    ring_burst_fx_spawn_eased_wings(spell, spell->timer);
    if (spell->timer < 2U) {
        spell->timer = 0x5BU;
        spell->state = 2;
        ring_burst_fx_spawn_radial_explosion(spell);
        menu_spell_clear_extra(spell);
        ring_spell_check_hit_and_play_se(spell, 2, 0.25f, 0x480080);
    }
}
