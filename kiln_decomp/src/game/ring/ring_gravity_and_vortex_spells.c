/* Gravity-moving burst orb, beam charge VFX, and ground-following vortex spell updates. */
#include "common.h"
#include "ring/ring_gravity_and_vortex_spells.h"
#include <stdlib.h>

#define RING_GV_PI 3.1415927410125732f
#define RING_GV_TWO_PI 6.2831854820251465f
#define RING_GV_HALF_PI 1.5707963705062866f
#define RING_GV_RAND_UNIT_SCALE (1.0f / 65536.0f)

void ring_gravity_burst_spell_update(RingGravityVortexSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingGravityVortexVec4 scale;
    RingGravityVortexVec4 color;
    u32 timer;
    f32 life_float;
    s32 count;
    s32 angle_idx;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 2, 1.0f);
    effect_spell_gravity_move_funcs[0](spell);

    timer = spell->timer;
    if (timer == 0x78U) {
        effect_particle_extra.param_00 = 0.75f;
        effect_particle_params.life = (s32)timer;
        effect_particle_params.fade = 0x10;
        effect_particle_params.param_08 = (s32)(spell->orb_size * 1000.0f);
        effect_particle_params.ctrl.raw = 0U;

        scale.vec[0] = spell->orb_alpha;
        scale.vec[1] = spell->orb_alpha;
        scale.vec[2] = spell->orb_alpha;

        effect_particle_extra.param_10 = -0.03f;
        menu_spell_get_palette_color(color.vec, 1, 0.4f);

        life_float = (f32)effect_particle_params.life;
        effect_particle_extra.color[0] = color.vec[0] / life_float;
        effect_particle_extra.color[1] = color.vec[1] / life_float;
        effect_particle_extra.color[2] = color.vec[2] / life_float;

        vel[0] = 0.7853982f;
        vel[2] = 0.0f;
        vel[1] = RING_GV_PI - (((f32)(rand() & 0xFFFF) * RING_GV_RAND_UNIT_SCALE) * RING_GV_TWO_PI);

        count = 3;
        do {
            vel[1] += RING_GV_HALF_PI;
            if (vel[1] > RING_GV_PI) {
                vel[1] -= RING_GV_TWO_PI;
            } else if (vel[1] < -RING_GV_PI) {
                vel[1] -= -RING_GV_TWO_PI;
            }
            count--;

            angle_idx = (s32)((vel[1] * 4096.0f) / RING_GV_TWO_PI) & 0xFFF;
            Vector_Copy(spawn_pos, spell->pos);
            spawn_pos[0] -= sin_cos_table[angle_idx] * 40.0f;
            spawn_pos[2] -= sin_cos_table[angle_idx + 0x400] * 40.0f;
            effect_spawn_particle(0xC, 0x37, spawn_pos, vel, scale.vec, color.vec);
        } while (count >= 0);
    }
}

void ring_beam_spawn_charge_fx(RingGravityVortexSpell *spell, f32 *pos, f32 *rot) {
    RingGravityVortexVec4 scale;
    RingGravityVortexVec4 color;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    if (spell->timer == 0x46U) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x19;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);

        color.vec[2] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[0] = 0.0f;
        scale.vec[0] = 0.15f;
        scale.vec[1] = 0.6f;
        effect_spawn_particle(0x19, 0x12, pos, rot, scale.vec, color.vec);

        effect_particle_params.life = 0x2D;
        effect_particle_params.fade = 0xF;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.color[0] = 64.0f;
        effect_particle_extra.color[1] = 64.0f;
        effect_particle_extra.color[2] = 64.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        scale.vec[0] = 2.0f;
        scale.vec[1] = 0.0f;
        color.vec[0] = 128.0f;
        color.vec[1] = 128.0f;
        color.vec[2] = 128.0f;
        effect_spawn_particle(0x17, 0x12, pos, rot, scale.vec, color.vec);
    }

    if (spell->timer == 0x41U) {
        effect_particle_params.life = 0x28;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.color[0] = 48.0f;
        effect_particle_extra.color[1] = 48.0f;
        effect_particle_extra.color[2] = 48.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        scale.vec[0] = 2.0f;
        scale.vec[1] = 0.0f;
        color.vec[0] = 128.0f;
        color.vec[1] = 128.0f;
        color.vec[2] = 128.0f;
        effect_spawn_particle(0x17, 0x12, pos, rot, scale.vec, color.vec);
    }

    if (spell->timer == 0x2DU) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x1E;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.10471975803375244f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        scale.vec[0] = 0.15f;
        scale.vec[1] = 1.5f;
        color.vec[0] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[2] = 0.0f;
        effect_spawn_particle(0x21, 0x10, pos, rot, scale.vec, color.vec);
    }
}

void ring_ground_vortex_spell_update(RingGravityVortexSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingGravityVortexVec4 scale;
    RingGravityVortexVec4 color;
    f32 ring_scale_y = 1.0f;
    u32 move_result;
    s32 particle_life;
    s32 angle_idx;
    f32 sin_step;
    f32 cos_step;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    effect_w33_c_find_spell_target(spell);
    if ((spell->timer & 0x1FU) == 0U) {
        menu_spell_clear_extra(spell);
    }

    if (spell->timer == 0x190U) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F9, 0x3C006C, spell->pos, 2560.0f);
    } else if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    move_result = effect_spell_move_ground_fn(spell);
    if (move_result == 1U) {
        spell->timer = move_result;
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
        return;
    }

    if ((spell->timer - 0x79U) < 0xF9U) {
        effect_check_spell_hit(spell, 4, 1.0f);
    }

    if ((game_frame_counter & 3U) == 0U) {
        if (spell->timer < 0xF0U) {
            particle_life = (s32)(spell->timer >> 1) + 1;
        } else {
            particle_life = 0x78;
        }

        angle_idx = (s32)((game_frame_counter & 0x7FU) << 5);
        sin_step = sin_cos_table[angle_idx];
        cos_step = sin_cos_table[angle_idx + 0x400];

        effect_particle_extra.param_00 = scale.vec[0] * 0.5f * 20.0f;
        effect_particle_params.param_14 = 0xBB8;
        effect_particle_extra.param_04 = spell->pos[0] - (sin_step * 64.0f);
        effect_particle_params.life = particle_life;
        effect_particle_params.param_08 = 0;
        effect_particle_extra.param_08 = spell->pos[2] - (cos_step * 64.0f);

        ring_scale_y = ((f32)particle_life / 10.0f) + 1.0f;
        effect_particle_params.param_0C = 0;
        effect_particle_params.param_10 = 0;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_0C = 0.3926991f;
        effect_particle_extra.param_10 = -4.0f;
        effect_particle_extra.color[0] = ring_vortex_color_bias_r;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;

        vel[0] = 0.0f;
        vel[1] = (f32)(rand() & 0xFFFF) * RING_GV_RAND_UNIT_SCALE * RING_GV_TWO_PI;
        effect_spawn_particle(0x39, 0x2A, spell->pos, vel, scale.vec, color.vec);

        effect_particle_extra.param_00 = 24.0f;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = spell->pos[0] - (sin_step * 64.0f);
        effect_particle_params.life = particle_life;
        effect_particle_params.ctrl.bytes[3] |= 1U;
        effect_particle_params.param_0C = 0x1E;
        effect_particle_extra.param_0C = 0.3926991f;
        effect_particle_extra.param_10 = -4.0f;
        effect_particle_extra.color[0] = ring_vortex_color_bias_r;
        effect_particle_extra.param_08 = spell->pos[2] - (cos_step * 64.0f);
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_params.param_08 = 0;
        effect_particle_extra.color[1] = 2.0f;

        scale.vec[0] = 2.0f;
        scale.vec[1] = 2.0f;
        scale.vec[2] = 2.0f;
        vel[1] = (f32)(rand() & 0xFFFF) * RING_GV_RAND_UNIT_SCALE * RING_GV_TWO_PI;
        vel[2] = RING_GV_PI - ((f32)(rand() & 0xFFFF) * RING_GV_RAND_UNIT_SCALE * RING_GV_TWO_PI);
        menu_spell_get_palette_color(color.vec, 2, 1.0f);
        effect_spawn_particle(0x58, 0x29, spell->pos, vel, scale.vec, color.vec);
    }

    angle_idx = (s32)((game_frame_counter & 0x7FU) << 5);
    if ((game_frame_counter & 7U) == 0U) {
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.color[0] = 96.0f;
        effect_particle_extra.color[1] = 96.0f;
        effect_particle_extra.color[2] = 96.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;

        vel[0] = 0.0f;
        vel[1] = 0.0f;
        vel[2] = 0.0f;
        scale.vec[0] = 1.0f;
        scale.vec[1] = ring_scale_y;
        color.vec[0] = 96.0f;
        color.vec[1] = 96.0f;
        color.vec[2] = 96.0f;

        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] = spell->pos[0] - (sin_cos_table[angle_idx] * 64.0f);
        spawn_pos[1] -= 5.0f;
        spawn_pos[2] = spell->pos[2] - (sin_cos_table[angle_idx + 0x400] * 64.0f);
        effect_spawn_particle(0x29, 0x12, spawn_pos, vel, scale.vec, color.vec);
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

        scale.vec[0] = 0.0f;
        scale.vec[1] = 4.0f;
        color.vec[0] = 96.0f;
        color.vec[1] = 96.0f;
        color.vec[2] = 80.0f;
        vel[0] = 0.0f;
        vel[1] = ((f32)(rand() & 0xFFFF) * RING_GV_RAND_UNIT_SCALE * RING_GV_TWO_PI) + -RING_GV_PI;
        vel[2] = 0.0f;

        spawn_pos[0] = spell->pos[0] - (sin_cos_table[angle_idx] * 64.0f);
        spawn_pos[1] = spell->pos[1];
        spawn_pos[2] = spell->pos[2] - (sin_cos_table[angle_idx + 0x400] * 64.0f);
        effect_spawn_particle(0xC, 0x2C, spawn_pos, vel, scale.vec, color.vec);
    }
}
