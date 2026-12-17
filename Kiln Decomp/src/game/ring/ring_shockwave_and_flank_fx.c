/* Ring spell shockwave bursts and twin flank wing/crest emitters. */
#include "common.h"
#include "ring/ring_shockwave_and_flank_fx.h"
#include <stdlib.h>

#define RING_RAND_UNIT_SCALE (1.0f / 65536.0f)

static void ring_shockwave_emit_burst(RingShockwaveFlankSpell *spell, s32 arc_life, s32 arc_fade, s32 arc_palette,
                                      s32 spark_life, s32 spark_fade, s32 spark_count, s32 flash_life, s32 flash_fade) {
    f32 unused_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingShockwaveFlankVec4 scale;
    RingShockwaveFlankVec4 color;
    s32 i;

    (void)unused_pos;

    scale = player_pillar_scale_two_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.life = arc_life;
    effect_particle_params.fade = arc_fade;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_04 = 1.6f;
    menu_spell_get_palette_color(effect_particle_extra.color, arc_palette, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    scale.vec[1] = 1.0f;
    scale.vec[2] = 1.0f;
    scale.vec[0] = 3.0f;

    for (i = 0; i < 0x18; i++) {
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * 24.0f) + 6.0f;
        vel[2] = PI - (((f32)i * TWO_PI) / 24.0f);
        effect_spawn_particle(0x25, 0xC, spell->pos, vel, scale.vec, color.vec);
    }

    effect_particle_extra.color[0] = 4.0f;
    effect_particle_params.life = spark_life;
    effect_particle_extra.param_00 = 8.0f;
    effect_particle_params.fade = spark_fade;
    effect_particle_params.param_0C = 0xF423F;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_10 = 0.04f;
    effect_particle_params.param_08 = 0;
    effect_particle_extra.color[2] = 4.0f;
    effect_particle_extra.color[1] = 4.0f;
    scale.vec[0] = 2.0f;
    scale.vec[2] = 2.0f;
    scale.vec[1] = 2.0f;
    color.vec[0] = 192.0f;
    color.vec[2] = 192.0f;
    color.vec[1] = 192.0f;

    for (i = 0; i < spark_count; i++) {
        vel[0] = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * TWO_PI) + (-PI);
        vel[1] = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * TWO_PI) + (-PI);
        effect_spawn_particle(0x22, 0x20, spell->pos, vel, scale.vec, color.vec);
    }

    effect_particle_params.life = flash_life;
    effect_particle_params.fade = flash_fade;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_params.ctrl.raw = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 6.0f;
    effect_spawn_particle(0x9E, 0xC, spell->pos, vel, scale.vec, color.vec);
    sound_ops_a_play_se_3d(0x216, 0x480080, spell->pos, 2560.0f);
}

static f32 ring_flank_wrap_angle(f32 angle) {
    if (angle > PI) {
        angle -= TWO_PI;
    } else if (angle < -PI) {
        angle -= -TWO_PI;
    }
    return angle;
}

void ring_shockwave_spawn_pulse_burst(RingShockwaveFlankSpell *spell) {
    ring_shockwave_emit_burst(spell, 8, 2, 4, 0x18, 0xC, 0xC, 8, 2);
}

void ring_shockwave_spawn_final_burst(RingShockwaveFlankSpell *spell) {
    ring_shockwave_emit_burst(spell, 0x14, 6, 0, 0x20, 0xC, 0x20, 0xC, 4);
}

void ring_flank_emit_wing_particles(RingShockwaveFlankSpell *spell) {
    static const f32 side_offsets[2] = { HALF_PI, -HALF_PI };
    RingShockwaveFlankVec4 spawn_pos;
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingShockwaveFlankVec4 scale;
    RingShockwaveFlankVec4 color;
    f32 yaw;
    s32 angle_idx;
    s32 i;

    spawn_pos = ring_flank_pos_offset_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_127_128_vec4;

    for (i = 0; i < 2; i++) {
        yaw = ring_flank_wrap_angle(spell->rot[1] + side_offsets[i]);
        angle_idx = (s32)((yaw * 4096.0f) / TWO_PI) & 0xFFF;

        Vector_Copy(spawn_pos.vec, spell->pos);
        spawn_pos.vec[0] -= sin_cos_table[angle_idx] * 384.0f;
        spawn_pos.vec[2] -= sin_cos_table[angle_idx + 0x400] * 384.0f;

        effect_particle_extra.color[0] = 192.0f;
        effect_particle_extra.param_00 = 16.0f;
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl.raw = 0;
        effect_particle_extra.param_04 = -0.005f;
        effect_particle_extra.param_08 = 0.10471975803375244f;
        scale.vec[0] = 3.0f;
        scale.vec[1] = 5.0f;
        effect_particle_extra.color[2] = 192.0f;
        effect_particle_extra.color[1] = 192.0f;

        vel[0] = (0.09817477f - ((f32)rand() * 0.19634954631328583f * RAND_SCALE)) + HALF_PI;
        vel[1] = PI - ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * TWO_PI);
        effect_spawn_particle(1, 0x14, spawn_pos.vec, vel, scale.vec, color.vec);

        scale.vec[0] = 14.0f;
        scale.vec[1] = -0.0002f;
        scale.vec[2] = 2.0f;
        effect_spawn_particle(3, 7, spawn_pos.vec, vel, scale.vec, color.vec);
    }
}

void ring_flank_spawn_crests(RingShockwaveFlankSpell *spell) {
    static const f32 side_offsets[2] = { HALF_PI, -HALF_PI };
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingShockwaveFlankVec4 scale;
    RingShockwaveFlankVec4 color;
    f32 yaw;
    s32 angle_idx;
    s32 i;

    scale = player_spell_scale_vec4;
    color = ring_flank_color_127_vec4;

    for (i = 0; i < 2; i++) {
        yaw = ring_flank_wrap_angle(spell->rot[1] + side_offsets[i]);
        vel[0] = 0.0f;
        vel[1] = yaw;
        vel[2] = 0.0f;
        angle_idx = (s32)((yaw * 4096.0f) / TWO_PI) & 0xFFF;

        effect_particle_params.life = 0x12A;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl.raw = 0;
        effect_particle_params.ctrl.bits.attr_flag_bit4 = 1;

        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] -= sin_cos_table[angle_idx] * 384.0f;
        spawn_pos[2] -= sin_cos_table[angle_idx + 0x400] * 384.0f;
        spell->active_slot = effect_spawn_particle(0x73, 0xA, spawn_pos, vel, scale.vec, color.vec);
    }
}
