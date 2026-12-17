/* Flame burst ring, continuous flame beam, beam detonation, and pillar burst spell handlers. */
#include "common.h"
#include "effect/effect_flame_beam_and_burst_spells.h"
#include <math.h>
#include <stdlib.h>

static f32 effect_rand_unit(void) {
    return (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f);
}

static f32 effect_wrap_angle_pi(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

static void effect_set_flat_particle_extra(f32 color_rgb) {
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.color[0] = color_rgb;
    effect_particle_extra.color[1] = color_rgb;
    effect_particle_extra.color[2] = color_rgb;
}

static void effect_emit_shockwave_ring(
    EffectFlameBeamSpell *spell,
    s32 life,
    s32 fade,
    f32 extra_rgb,
    f32 scale_x,
    f32 scale_y,
    f32 color_rgb,
    f32 *work_vel,
    EffectFlameBeamVec4 *work_scale,
    EffectFlameBeamVec4 *work_color
) {
    effect_set_flat_particle_extra(extra_rgb);
    effect_particle_params.life = life;
    effect_particle_params.fade = fade;
    effect_particle_params.ctrl.raw = 0U;

    work_vel[0] = 1.5707963705062866f;
    work_vel[1] = 0.0f;
    work_vel[2] = 0.0f;
    work_scale->vec[0] = scale_x;
    work_scale->vec[1] = scale_y;
    work_color->vec[0] = color_rgb;
    work_color->vec[1] = color_rgb;
    work_color->vec[2] = color_rgb;
    effect_spawn_particle(0x17, 0x12, spell->pos, work_vel, work_scale->vec, work_color->vec);
}

void effect_flame_burst_ring_update(EffectFlameBeamSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectFlameBeamVec4 work_scale;
    EffectFlameBeamVec4 work_color;
    f32 radius;
    f32 angle;
    f32 scale_val;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (((spell->timer % 12U) == 0U) && (spell->timer < 0x19U)) {
        effect_emit_shockwave_ring(
            spell, 0x3C, 0x24, 64.0f, spell->move_speed * 1.75f, spell->move_speed * 8.0f, 64.0f,
            work_vel, &work_scale, &work_color
        );
    }

    if (spell->timer == 0x28U) {
        effect_emit_shockwave_ring(
            spell, 0x18, 0xC, 48.0f, spell->move_speed, 0.0f, 127.0f,
            work_vel, &work_scale, &work_color
        );
        effect_emit_shockwave_ring(
            spell, 0x64, 0x3C, 16.0f, spell->move_speed, spell->move_speed * 10.0f, 32.0f,
            work_vel, &work_scale, &work_color
        );
    }

    if ((spell->timer - 0xAU) < 4U) {
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0x12;
        effect_particle_params.ctrl.raw = 0U;
        effect_set_flat_particle_extra(64.0f);
        work_vel[0] = 1.5707963705062866f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;

        for (i = 1; i >= 0; i--) {
            radius = (effect_rand_unit() * 150.0f) + 50.0f;
            angle = 3.1415927410125732f - (effect_rand_unit() * 6.2831854820251465f);
            work_scale.vec[0] = 0.0f;
            work_scale.vec[1] = ((effect_rand_unit() * 1.5f) + 1.0f) * spell->move_speed;
            work_color.vec[0] = 64.0f;
            work_color.vec[1] = 64.0f;
            work_color.vec[2] = 64.0f;
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= (radius * sinf(angle)) * spell->move_speed;
            work_pos[2] -= (radius * cosf(angle)) * spell->move_speed;
            effect_spawn_particle(0x17, 0x12, work_pos, work_vel, work_scale.vec, work_color.vec);
        }
    }

    if (spell->timer >= 0x27U) {
        for (i = 0; i < 8; i++) {
            effect_particle_params.life = 0x1E;
            effect_particle_params.fade = 0x14;
            effect_particle_params.param_08 = 0;
            effect_particle_params.param_0C = (s32)spell->pos[1];
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_00 = ((effect_rand_unit() * 5.0f) + 2.5f) * spell->move_speed;
            work_vel[0] = (effect_rand_unit() * 0.3926991f) + 0.3926991f;
            work_vel[1] = 3.1415927410125732f - (((f32)i * 0.125f) * 6.2831854820251465f);
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= (sinf(work_vel[1]) * 25.0f) * spell->move_speed;
            work_pos[2] -= (cosf(work_vel[1]) * 25.0f) * spell->move_speed;
            work_color.vec[3] = 96.0f;
            scale_val = ((effect_rand_unit() * 3.0f) + 2.0f) * spell->move_speed;
            work_scale.vec[0] = scale_val;
            work_scale.vec[1] = scale_val;
            work_scale.vec[2] = scale_val;
            effect_particle_extra.param_10 = scale_val / (f32)effect_particle_params.life;
            menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.01f);
            menu_spell_get_palette_color(work_color.vec, 3, 0.75f);
            effect_spawn_particle(2, 0x20, work_pos, work_vel, work_scale.vec, work_color.vec);
        }
    }
}

void effect_flame_beam_spell_update(EffectFlameBeamSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectFlameBeamVec4 work_scale;
    EffectFlameBeamVec4 work_color;
    f32 beam_scale;
    f32 burst_dist;
    f32 horiz_dist;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;
    beam_scale = 1.0f;

    effect_w33_c_find_spell_target(spell);
    effect_spell_state_funcs[0](spell);

    if (spell->timer < 0x3CU) {
        beam_scale = (f32)spell->timer / 60.0f;
    } else if (spell->timer >= 0x155U) {
        beam_scale = (f32)(0x190U - spell->timer) / 60.0f;
    }

    if ((game_frame_counter & 3U) == 0U) {
        effect_particle_params.life = 8;
        effect_particle_params.fade = 4;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.09817477f;
        menu_spell_get_palette_color(effect_particle_extra.color, 0, 0.6f);
        menu_spell_get_palette_color(work_color.vec, 8, 0.3f);
        work_scale.vec[0] = beam_scale * 0.05f;
        work_scale.vec[1] = beam_scale;
        effect_spawn_particle(0x49, 0x12, spell->pos, spell->rot, work_scale.vec, work_color.vec);

        effect_set_flat_particle_extra(127.0f);
        work_vel[0] = spell->rot[0] + 1.5707963705062866f;
        work_vel[1] = spell->rot[1];
        work_vel[2] = 0.0f;
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl.raw = 0U;
        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = beam_scale;
        effect_spawn_particle(0x39, 0x12, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    if ((game_frame_counter & 3U) == 2U) {
        effect_particle_params.life = 8;
        effect_particle_params.fade = 4;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.09817477f;
        menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
        menu_spell_get_palette_color(work_color.vec, 4, 0.5f);
        work_scale.vec[0] = beam_scale * 0.05f;
        work_scale.vec[1] = beam_scale * 0.75f;
        effect_spawn_particle(0x49, 0x12, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    }

    if ((game_frame_counter & 0x1FU) == 0U) {
        effect_particle_params.ctrl.raw = 0U;
        Vector_Copy(work_pos, spell->pos);
        work_vel[0] = (-spell->rot[0] + 0.3926991f) - (effect_rand_unit() * 0.7853982f);
        work_vel[1] = spell->rot[1] + 3.1415927410125732f;
        if (work_vel[1] > 3.1415927410125732f) {
            work_vel[1] -= 6.2831854820251465f;
        }
        burst_dist = (effect_rand_unit() * 64.0f) + 32.0f;
        horiz_dist = burst_dist * cosf(work_vel[0]);
        work_pos[0] -= horiz_dist * sinf(work_vel[1]);
        work_pos[1] -= burst_dist * sinf(work_vel[0]);
        work_pos[2] -= horiz_dist * cosf(work_vel[1]);
        effect_flame_beam_burst_funcs[0](spell, work_pos);
    }

    if ((game_frame_counter & 0x1FU) == 0x10U) {
        effect_particle_params.ctrl.raw = 0U;
        effect_flame_beam_burst_funcs[0](spell, spell->pos);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 2, 0.6f);
}

void effect_flame_beam_burst_emit(EffectFlameBeamSpell *spell, f32 *burst_pos) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectFlameBeamVec4 work_scale;
    EffectFlameBeamVec4 work_color;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    sound_ops_a_play_se_3d(0x202, 0x3C006C, spell->pos, 2560.0f);

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 0x14;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.09817477f;
    effect_particle_extra.param_08 = 0.09817477f;
    effect_particle_extra.param_0C = 0.09817477f;
    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 2.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(work_color.vec, 0, 0.4f);
    effect_spawn_particle(0x1E, 0x12, burst_pos, spell->rot, work_scale.vec, work_color.vec);

    for (i = 1; i >= 0; i--) {
        effect_particle_params.life = 0x20;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 3.5f;
        work_vel[0] = 3.1415927410125732f - (effect_rand_unit() * 6.2831854820251465f);
        work_vel[1] = 3.1415927410125732f - (effect_rand_unit() * 6.2831854820251465f);
        work_vel[2] = 3.1415927410125732f - (effect_rand_unit() * 6.2831854820251465f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        menu_spell_get_palette_color(work_color.vec, 4, 0.4f);
        effect_spawn_particle(0x1F, 0x12, burst_pos, work_vel, work_scale.vec, work_color.vec);
    }

    effect_particle_params.life = 0x18;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 6.0f;
    work_vel[0] = 3.1415927410125732f - (effect_rand_unit() * 6.2831854820251465f);
    work_vel[1] = 3.1415927410125732f - (effect_rand_unit() * 6.2831854820251465f);
    work_vel[2] = 3.1415927410125732f - (effect_rand_unit() * 6.2831854820251465f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.6f);
    menu_spell_get_palette_color(work_color.vec, 4, 0.4f);
    effect_spawn_particle(0x29, 0x12, burst_pos, work_vel, work_scale.vec, work_color.vec);

    effect_particle_params.life = 0x40;
    effect_particle_params.fade = 0xC;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.ctrl.bytes[2] = 4U;
    effect_particle_extra.param_10 = 0.0f;
    effect_particle_extra.color[0] = 32.0f;
    effect_particle_extra.color[1] = 32.0f;
    effect_particle_extra.color[2] = 32.0f;
    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 8.0f;
    work_color.vec[0] = 0.0f;
    work_color.vec[1] = 0.0f;
    work_color.vec[2] = 0.0f;
    menu_spell_get_palette_color(work_color.vec, 4, 0.0f);
    effect_spawn_particle(0xC, 0x10, burst_pos, spell->rot, work_scale.vec, work_color.vec);

    effect_particle_extra.color[0] = 0.0f;
    effect_particle_extra.color[1] = 48.0f;
    effect_particle_extra.color[2] = 48.0f;
    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 6.0f;
    work_color.vec[0] = 0.0f;
    work_color.vec[1] = 0.0f;
    work_color.vec[2] = 0.0f;
    effect_spawn_particle(0xC, 0x10, burst_pos, spell->rot, work_scale.vec, work_color.vec);

    menu_spell_clear_extra(spell);
}

void effect_flame_pillar_burst_update(EffectFlameBeamSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectFlameBeamVec4 work_scale;
    EffectFlameBeamVec4 work_color;
    f32 radius;
    f32 angle;
    f32 scale_val;
    u32 saved_timer;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer < 4U) {
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0x12;
        effect_particle_params.ctrl.raw = 0U;
        effect_set_flat_particle_extra(64.0f);
        work_vel[0] = 1.5707963705062866f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;

        for (i = 3; i >= 0; i--) {
            radius = (effect_rand_unit() * 300.0f) + 250.0f;
            angle = 3.1415927410125732f - (effect_rand_unit() * 6.2831854820251465f);
            work_scale.vec[0] = 0.0f;
            work_scale.vec[1] = (((effect_rand_unit() * 1.5f) + 0.5f) * 2.0f) * spell->move_speed;
            work_color.vec[0] = 64.0f;
            work_color.vec[1] = 64.0f;
            work_color.vec[2] = 64.0f;
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= (radius * sinf(angle)) * spell->move_speed;
            work_pos[2] -= (radius * cosf(angle)) * spell->move_speed;
            effect_spawn_particle(0x17, 0x12, work_pos, work_vel, work_scale.vec, work_color.vec);
        }
    }

    saved_timer = spell->timer;
    if (saved_timer == 0x28U) {
        effect_emit_shockwave_ring(
            spell, 0x18, 0xC, 48.0f, spell->move_speed, 0.0f, 127.0f,
            work_vel, &work_scale, &work_color
        );
        effect_emit_shockwave_ring(
            spell, 0x64, 0x3C, 32.0f, spell->move_speed, spell->move_speed * 16.0f, 64.0f,
            work_vel, &work_scale, &work_color
        );

        if (spell->timer == saved_timer) {
            effect_particle_params.life = 0x50;
            effect_particle_params.fade = 0x1E;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_00 = 8.0f;
            effect_particle_extra.param_04 = 6.0f;
            effect_particle_extra.param_08 = 0.0f;
            work_vel[0] = 0.0f;
            work_vel[1] = spell->rot[1];
            work_vel[2] = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0f);
            menu_spell_get_palette_color(work_color.vec, 4, 1.5f);
            effect_spawn_particle(0x24, 0xB, spell->pos, work_vel, work_scale.vec, work_color.vec);
        }
    }

    if (spell->timer >= 0x24U) {
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0x14;
        effect_particle_params.param_08 = 0;
        effect_particle_params.param_0C = (s32)spell->pos[1];
        effect_particle_params.ctrl.raw = 0U;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
        menu_spell_get_palette_color(work_color.vec, 3, 0.5f);

        for (i = 5; i >= 0; i--) {
            effect_particle_extra.param_00 = ((effect_rand_unit() * 7.0f) + 10.0f) * spell->move_speed;
            work_vel[0] = (effect_rand_unit() * 0.5235988f) + 0.7853982f;
            angle = ((spell->rot[1] + 3.1415927410125732f) + 0.3926991f) - (effect_rand_unit() * 0.7853982f);
            work_vel[1] = effect_wrap_angle_pi(angle);
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= (sinf(work_vel[1]) * 25.0f) * spell->move_speed;
            work_pos[2] -= (cosf(work_vel[1]) * 25.0f) * spell->move_speed;
            work_color.vec[3] = 96.0f;
            scale_val = ((effect_rand_unit() * 2.0f) + 1.0f) * spell->move_speed;
            work_scale.vec[0] = scale_val;
            work_scale.vec[1] = scale_val;
            work_scale.vec[2] = scale_val;
            effect_particle_extra.param_10 = scale_val / (f32)effect_particle_params.life;
            effect_spawn_particle(0x22, 0x20, work_pos, work_vel, work_scale.vec, work_color.vec);
        }
    }
}
