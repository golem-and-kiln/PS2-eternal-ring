/* Ring homing steering, gravity impact checks, helix orbit helpers, and spark/burst emitters. */
#include "common.h"
#include "ring/ring_homing_and_helix_helpers.h"
#include <math.h>
#include <stdlib.h>

#define RING_HOMING_RAND_SCALE (1.0f / 65536.0f)

static f32 ring_wrap_signed_angle(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle -= -6.2831854820251465f;
    }
    return angle;
}

void ring_calc_orb_pulse_scale(RingHomingHelixSpell *spell, f32 *out_scale) {
    f32 scale;

    if (spell->timer < 0x1EU) {
        scale = (f32)spell->timer / 30.0f;
    } else {
        scale = (sinf((f32)(game_frame_counter & 0x1FU) * 0.03125f * 6.2831854820251465f) * 0.05f) + 1.0f;
    }
    out_scale[0] = scale;
    out_scale[2] = scale;
    out_scale[1] = scale;
}

s32 ring_step_gravity_projectile_hit(RingHomingHelixSpell *spell) {
    RingHomingHelixSpell *spawned;
    s32 move_result;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    move_result = effect_spell_gravity_move_funcs[0](spell);

    switch (move_result) {
    case 1:
        spell->timer = 1U;
        return 1;
    case 2:
        spawned = effect_w29_b_spawn_spell(0x10, spell->pos, spell->rot, spell->kind, spell->flags);
        spell->timer = 1U;
        spawned->damage = spell->damage;
        return 1;
    default:
        if (effect_check_spell_hit(spell, 2, 1.0f) != 0) {
            spawned = effect_w29_b_spawn_spell(0x10, spell->pos, spell->rot, spell->kind, spell->flags);
            spell->timer = 1U;
            spawned->damage = spell->damage;
            return 1;
        }
        return 0;
    }
}

s32 ring_update_twin_bone_arc(RingHomingHelixSpell *spell) {
    f32 pos_a[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 pos_b[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 scale[4];
    f32 color[4];
    RingHomingHelixOwnerSlot *owner;
    f32 dist;
    s32 iter;

    owner = spell->owner;
    if ((owner == NULL) || ((owner->flags & 0x80U) != 0U)) {
        return 1;
    }

    if ((game_frame_counter & 1U) != 0U) {
        gfx_find_bone_marker_pos(owner->actor, 0x1A, pos_a);
        gfx_find_bone_marker_pos(spell->owner->actor, 0x1D, pos_b);
    } else {
        gfx_find_bone_marker_pos(owner->actor, 0x1D, pos_a);
        gfx_find_bone_marker_pos(spell->owner->actor, 0x1A, pos_b);
    }

    dist = Vec_Distance3D(pos_a, pos_b);
    effect_particle_extra.param_00 = dist;
    if (dist < 30.0f) {
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.tag.low = 1;
        effect_particle_params.tag.high = 0;
        effect_particle_params.life = 1;
        effect_particle_params.param_10 = 1;
        effect_particle_params.param_14 = 0x64;
        effect_particle_params.param_18 = 0;
        effect_particle_params.ctrl.bytes[3] = 0U;
        effect_particle_extra.param_04 = pos_a[0];
        effect_particle_extra.param_08 = pos_a[1];
        effect_particle_extra.param_0C = pos_a[2];

        for (iter = 1; iter >= 0; iter--) {
            scale[0] = 0.5f;
            scale[1] = 0.5f;
            scale[2] = 0.1f;
            scale[3] = 1.0f;
            color[0] = 0.0f;
            color[1] = 0.0f;
            color[2] = 0.0f;
            color[3] = 128.0f;
            menu_spell_get_palette_color(color, 7, 1.0f);
            effect_spawn_particle(0xB, 0x2B, pos_b, spell->rot, scale, color);
        }
    }

    spell->timer = 0xC9U;
    spell->pos[0] = (pos_a[0] + pos_b[0]) * 0.5f;
    spell->pos[1] = (pos_a[1] + pos_b[1]) * 0.5f;
    spell->pos[2] = (pos_a[2] + pos_b[2]) * 0.5f;
    return 0;
}

void ring_emit_jittered_spark_particle(RingHomingHelixSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingHomingHelixVec4 scale;
    RingHomingHelixVec4 color;

    scale = effect_vec4_0_1_1_1;
    color = effect_color_gold_128_vec4;

    if ((spell->sub_timer & 7) != 0) {
        return;
    }

    effect_particle_params.tag.low = 0xC;
    effect_particle_params.tag.high = 8;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_10 = 1.0471975803375244f;
    scale.vec[1] = ((f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE * 2.75f) + 0.75f;
    Vector_Copy(spawn_pos, spell->pos);
    spawn_pos[0] += 32.0f - ((f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE * 64.0f);
    spawn_pos[1] += 32.0f - ((f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE * 64.0f);
    spawn_pos[2] += 32.0f - ((f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE * 64.0f);
    menu_spell_get_palette_color(color.vec, 7, 0.25f);
    menu_spell_get_palette_color(effect_particle_extra.color, 7, 1.0f);
    effect_spawn_particle(0x22, 0x10, spawn_pos, spell->rot, scale.vec, color.vec);
}

s32 ring_steer_homing_projectile(RingHomingHelixSpell *spell) {
    f32 target_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingHomingHelixSpell *spawned;
    f32 dist;
    f32 jitter;

    target_pos[0] = spell->target_pos[0];
    target_pos[1] = spell->target_pos[1];
    target_pos[2] = spell->target_pos[2];

    effect_aim_rot_toward(spell->pos, spell->rot, target_pos, 3.1415927410125732f);
    dist = Vec_Distance3D(target_pos, spell->pos);
    jitter = (dist * 1.5707963705062866f) / spell->speed;

    if (spell->phase_timer != 0) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        if (effect_check_spell_hit(spell, 2, spell->hit_scale) != 0) {
            spawned = effect_w29_b_spawn_spell(0x10, spell->pos, spell->rot, spell->kind, spell->flags);
            spawned->damage = spell->damage;
            return 1;
        }
    }

    if (dist < (spell->orbit.radius_scale * 64.0f)) {
        return 1;
    }

    if ((spell->step_limit < spell->sub_timer) && (spell->step_limit != 0)) {
        return 1;
    }

    spell->rot[0] = ring_wrap_signed_angle(
        spell->rot[0] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE))));
    spell->rot[1] = ring_wrap_signed_angle(
        spell->rot[1] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE))));
    return 0;
}

void ring_helix_compute_orbit_points(RingHomingHelixSpell *spell, f32 *out_pos_a, f32 *out_pos_b, f32 radius) {
    s32 idx_a;
    s32 idx_b;
    f32 offset_x;
    f32 offset_y;
    f32 offset_z;

    spell->orbit_phase_a += 0.02454369328916073f;
    if (spell->orbit_phase_a > 3.1415927410125732f) {
        spell->orbit_phase_a -= 6.2831854820251465f;
    }

    spell->orbit.orbit_phase_b -= 0.05711987f;
    if (spell->orbit.orbit_phase_b < -3.1415927410125732f) {
        spell->orbit.orbit_phase_b += 6.2831854820251465f;
    }

    idx_a = (s32)((spell->orbit_phase_a * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    idx_b = (s32)((spell->orbit.orbit_phase_b * 4096.0f) / 6.2831854820251465f) & 0xFFF;

    offset_x = radius * sin_cos_table[idx_a + 0x400] * sin_cos_table[idx_b];
    offset_y = radius * sin_cos_table[idx_a];
    offset_z = radius * sin_cos_table[idx_a + 0x400] * sin_cos_table[idx_b + 0x400];

    out_pos_a[0] = spell->pos[0] + offset_x;
    out_pos_a[1] = spell->pos[1] + offset_y;
    out_pos_a[2] = spell->pos[2] + offset_z;

    out_pos_b[0] = spell->pos[0] - offset_x;
    out_pos_b[1] = spell->pos[1] - offset_y;
    out_pos_b[2] = spell->pos[2] - offset_z;
}

void ring_helix_spawn_arc_segment(RingHomingHelixSpell *spell, f32 *pos_a, f32 *pos_b) {
    RingHomingHelixVec4 scale;
    RingHomingHelixVec4 color;
    f32 dist;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    dist = Vec_Distance3D(pos_a, pos_b);
    effect_particle_extra.param_00 = dist;
    if (dist < 50.0f) {
        return;
    }

    effect_particle_extra.param_04 = pos_b[0];
    effect_particle_extra.param_08 = pos_b[1];
    effect_particle_extra.param_0C = pos_b[2];
    effect_particle_params.tag.low = 1;
    effect_particle_params.tag.high = 0;
    effect_particle_params.life = 2;
    effect_particle_params.param_10 = 1;
    effect_particle_params.param_14 = 0x64;
    effect_particle_params.param_18 = 0;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.ctrl.bytes[3] = 0U;
    scale.vec[0] = 0.25f;
    scale.vec[1] = 0.25f;
    scale.vec[2] = 0.125f;
    menu_spell_get_palette_color(color.vec, 4, 2.0f);
    effect_spawn_particle(0xB, 0x2B, pos_a, spell->rot, scale.vec, color.vec);
}

void ring_emit_helix_burst_particles(RingHomingHelixSpell *spell) {
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingHomingHelixVec4 scale;
    RingHomingHelixVec4 color;
    s32 step_ms;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    if (spell->timer >= 0x2EU) {
        return;
    }

    effect_particle_extra.param_00 = 128.0f;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.tag.low = 0x3C;
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0x28;
    effect_particle_extra.param_04 = spell->pos[0];
    effect_particle_extra.param_08 = spell->pos[2];
    effect_particle_extra.param_0C = 0.09817477f;
    effect_particle_extra.param_10 = -10.0f;
    effect_particle_extra.color[0] = -0.2f;
    effect_particle_extra.color[1] = -10.0f;
    effect_particle_extra.color[2] = 0.0f;
    scale.vec[0] = 2.0f;
    scale.vec[1] = 2.0f;
    scale.vec[2] = 2.0f;
    vel[1] = (f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE * 6.2831854820251465f;
    effect_spawn_particle(0x22, 0x29, spell->pos, vel, scale.vec, color.vec);

    if (((f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE) <= 0.3f) {
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.tag.low = 0x2D;
        effect_particle_params.life = 0;
        effect_particle_params.fade = 0x1E;
        step_ms = ((rand() % 3) + 5) * 1000;
        effect_particle_params.param_10 = step_ms;
        effect_particle_params.param_14 = step_ms >> 2;
        effect_particle_extra.param_00 = scale.vec[0] * 0.5f * 20.0f;
        effect_particle_extra.param_04 = spell->pos[0];
        effect_particle_extra.param_08 = spell->pos[2];
        effect_particle_extra.param_0C = 0.3926991f;
        effect_particle_extra.param_10 = -5.0f;
        effect_particle_extra.color[0] = -0.1f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;
        vel[0] = 1.5707963705062866f - ((f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE * 0.3926991f);
        vel[1] = (f32)(rand() & 0xFFFF) * RING_HOMING_RAND_SCALE * 6.2831854820251465f;
        effect_spawn_particle(0x1F, 0x2A, spell->pos, vel, scale.vec, color.vec);
    }
}
