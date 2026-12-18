/* Ring spell charge sparks, radial burst, and twin-wing particle emitters. */
#include "common.h"
#include "ring/ring_burst_fx.h"
#include <math.h>
#include <stdlib.h>

#define RING_RAND_UNIT_SCALE (1.0f / 65536.0f)

void ring_burst_fx_spawn_charge_sparks(RingBurstFxSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingBurstFxVec4 scale;
    RingBurstFxVec4 color;
    f32 radius;
    f32 rand_unit;
    s32 i;

    rand();
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    if (spell->timer == 0xC) {
        for (i = 0; i < 3; i++) {
            effect_particle_extra.color[1] = 124.0f;
            effect_particle_extra.color[2] = 108.0f;
            scale.vec[1] = 8.0f;
            effect_particle_params.life = 0x1C;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.param_0C = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_04 = 0.0f;
            effect_particle_extra.color[0] = 128.0f;
            scale.vec[0] = 0.0f;

            vel[0] = (f32)(((f64)((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * PI)) + ring_burst_fx_neg_half_pi);
            vel[1] = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * TWO_PI) + (-PI);
            vel[2] = 0.0f;

            color.vec[2] = 0.0f;
            color.vec[1] = 0.0f;
            color.vec[0] = 0.0f;
            effect_spawn_particle(0x29, 0x12, spell->pos, vel, scale.vec, color.vec);
        }
    }

    if (spell->timer < 0xDU) {
        scale.vec[0] = 0.0f;
        rand_unit = (f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 0xA;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 144.0f;
        effect_particle_extra.color[2] = 96.0f;
        color.vec[1] = 108.0f;
        scale.vec[1] = (rand_unit * 18.0f) + 8.0f;
        effect_particle_extra.param_10 = 0.0f;
        color.vec[0] = 96.0f;
        color.vec[2] = 32.0f;
        Vector_Copy(spawn_pos, spell->pos);

        vel[0] = (f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * TWO_PI;
        vel[1] = (f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * TWO_PI;
        radius = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * 96.0f) + 32.0f;
        scale.vec[2] = radius;

        spawn_pos[0] -= (radius * cosf(vel[0])) * sinf(vel[1]);
        spawn_pos[1] -= radius * sinf(vel[0]);
        spawn_pos[2] -= (radius * cosf(vel[0])) * cosf(vel[1]);

        effect_particle_params.life = (rand() % 5) + 0xF;
        effect_spawn_particle(1, 0x10, spawn_pos, vel, scale.vec, color.vec);
    }
}

void ring_burst_fx_spawn_radial_explosion(RingBurstFxSpell *spell) {
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingBurstFxVec4 scale;
    RingBurstFxVec4 color;
    s32 i;

    scale = player_pillar_scale_two_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.life = 0x10;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 1.6f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    scale.vec[1] = 1.0f;
    scale.vec[2] = 1.0f;
    scale.vec[0] = 3.0f;

    for (i = 0; i < 0x28; i++) {
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * 24.0f) + 6.0f;
        vel[2] = PI - (((f32)i * TWO_PI) / 40.0f);
        effect_spawn_particle(0x25, 0xC, spell->pos, vel, scale.vec, color.vec);
    }

    effect_particle_extra.color[0] = 4.0f;
    effect_particle_params.life = 0x20;
    effect_particle_extra.param_00 = 8.0f;
    effect_particle_params.fade = 0x10;
    effect_particle_params.param_0C = 0xF423F;
    effect_particle_params.ctrl = 0;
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

    for (i = 0; i < 0x18; i++) {
        vel[0] = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * TWO_PI) + (-PI);
        vel[1] = ((f32)(rand() & 0xFFFF) * RING_RAND_UNIT_SCALE * TWO_PI) + (-PI);
        effect_spawn_particle(0x22, 0x20, spell->pos, vel, scale.vec, color.vec);
    }

    effect_particle_params.life = 8;
    effect_particle_params.fade = 2;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 6.0f;
    effect_spawn_particle(0x9E, 0xC, spell->pos, vel, scale.vec, color.vec);
    sound_ops_a_play_se_3d(0x216, 0x480080, spell->pos, 2560.0f);
}

void ring_burst_fx_spawn_expanding_wings(RingBurstFxSpell *spell, s32 step) {
    static const f32 side_offsets[2] = { HALF_PI, -HALF_PI };
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingBurstFxVec4 scale;
    RingBurstFxVec4 color;
    f32 orbit_radius;
    f32 yaw;
    s32 angle_idx;
    s32 i;

    scale = player_spell_scale_vec4;
    color = effect_color_128_vec4;
    orbit_radius = (f32)step * 50.0f;

    for (i = 0; i < 2; i++) {
        effect_particle_params.ctrl = 0;
        ((volatile RingBurstFxParticleFlags *)&effect_particle_params.ctrl)->attr_flag_bit4 = 1;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;

        vel[0] = PI - (((f32)(step % 8) * TWO_PI) * 0.125f);
        yaw = spell->rot[1] + side_offsets[i];
        if (yaw > PI) {
            yaw -= TWO_PI;
        } else if (yaw < -PI) {
            yaw -= -TWO_PI;
        }
        vel[1] = yaw;
        vel[2] = 0.0f;

        angle_idx = (s32)((yaw * 4096.0f) / TWO_PI) & 0xFFF;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] -= orbit_radius * sin_cos_table[angle_idx];
        spawn_pos[2] -= orbit_radius * sin_cos_table[angle_idx + 0x400];
        spawn_pos[1] += 32.0f;

        scale.vec[0] = 2.5f;
        scale.vec[2] = 2.5f;
        scale.vec[1] = 2.5f;
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        effect_spawn_particle(0x76, 0xA, spawn_pos, vel, scale.vec, color.vec);

        if ((step & 3) == 0) {
            effect_particle_params.life = 0x10;
            effect_particle_params.fade = 8;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.param_0C = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_04 = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
            menu_spell_get_palette_color(color.vec, 4, 1.0f);
            scale.vec[0] = 8.0f;
            scale.vec[1] = 16.0f;
            vel[0] = HALF_PI;
            vel[1] = spell->rot[1];
            vel[2] = 0.0f;
            effect_spawn_particle(0x29, 0x12, spawn_pos, vel, scale.vec, color.vec);
        }
    }
}

void ring_burst_fx_spawn_eased_wings(RingBurstFxSpell *spell, s32 step) {
    static const f32 side_offsets[2] = { HALF_PI, -HALF_PI };
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingBurstFxVec4 scale;
    RingBurstFxVec4 color;
    f32 orbit_radius;
    f32 yaw;
    s32 angle_idx;
    s32 i;

    scale = player_spell_scale_vec4;
    color = effect_color_128_vec4;

    if (step >= 0x60) {
        orbit_radius = 0.0f;
    } else if ((u32)(step - 0x20) < 0x40U) {
        orbit_radius = 384.0f * sin_cos_table[(0x60 - step) << 4];
    } else if ((u32)(step - 8) < 0x18U) {
        orbit_radius = 384.0f;
    } else {
        orbit_radius = (f32)step * 48.0f;
    }

    effect_particle_params.ctrl = 0;
    ((volatile RingBurstFxParticleFlags *)&effect_particle_params.ctrl)->attr_flag_bit4 = 1;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    vel[0] = 2.3561945f;
    vel[2] = 0.0f;
    scale.vec[0] = 2.5f;
    scale.vec[2] = 2.5f;
    scale.vec[1] = 2.5f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);

    for (i = 0; i < 2; i++) {
        yaw = spell->rot[1] + side_offsets[i];
        if (yaw > PI) {
            yaw -= TWO_PI;
        } else if (yaw < -PI) {
            yaw -= -TWO_PI;
        }
        vel[1] = yaw;

        angle_idx = (s32)((yaw * 4096.0f) / TWO_PI) & 0xFFF;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] -= orbit_radius * sin_cos_table[angle_idx];
        spawn_pos[2] -= orbit_radius * sin_cos_table[angle_idx + 0x400];
        spawn_pos[1] += 32.0f;
        effect_spawn_particle(0x76, 0xA, spawn_pos, vel, scale.vec, color.vec);
    }
}
