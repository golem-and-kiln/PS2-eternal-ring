/* Ring spell wave and radial scatter particle emitter updates and no-op callbacks. */
#include "common.h"
#include "ui/ui_spell_burst.h"
#include <math.h>
#include <stdlib.h>

void ui_spell_burst_emit_ring_wave(UiSpellBurstEffect *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_scale[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiSpellBurstVec4 work_color;

    work_color = effect_color_127_64_vec4;

    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 3;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.color[0] = 192.0f;
    effect_particle_extra.color[1] = 192.0f;
    effect_particle_extra.color[2] = 192.0f;
    work_vel[0] = 0.0f;
    work_vel[1] = 0.0f;
    work_vel[2] = 0.0f;
    work_color.vec[0] = 128.0f;
    work_color.vec[1] = 128.0f;
    work_color.vec[2] = 128.0f;
    work_scale[0] = 0.0f;
    work_scale[1] = 2.5f;
    effect_spawn_particle(0x29, 0x12, spell->pos, work_vel, work_scale, work_color.vec);

    work_scale[0] = 0.0f;
    work_scale[1] = 5.0f;
    effect_spawn_particle(0x29, 0x12, spell->pos, work_vel, work_scale, work_color.vec);

    effect_particle_params.life = 6;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.color[0] = 192.0f;
    effect_particle_extra.color[1] = 192.0f;
    effect_particle_extra.color[2] = 192.0f;
    work_vel[0] = 1.5707963705062866f;
    work_vel[1] = 0.0f;
    work_vel[2] = 0.0f;
    work_scale[0] = 0.0f;
    work_scale[1] = 2.0f;
    work_color.vec[0] = 128.0f;
    work_color.vec[1] = 128.0f;
    work_color.vec[2] = 128.0f;
    effect_spawn_particle(0x9E, 0x12, spell->pos, work_vel, work_scale, work_color.vec);

    effect_w29_b_set_spell_faction(spell, 0);
}

void ui_spell_burst_emit_scatter(UiSpellBurstEffect *spell) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_scale[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiSpellBurstVec4 spawn_color;
    f32 fade_step;
    f32 elapsed_time;
    f32 radial_dist;
    f32 particle_scale;
    s32 rand_sample;
    s32 i;

    spawn_color = effect_color_127_vec4;

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 8;
    effect_particle_params.param_08 = 0;
    effect_particle_params.param_0C = 0xF423F;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.02f);
    menu_spell_get_palette_color(spawn_color.vec, 4, 0.75f);

    fade_step = spawn_color.vec[0] / (f32)effect_particle_params.life;
    effect_particle_extra.color[0] = fade_step;
    effect_particle_extra.color[1] = fade_step;
    effect_particle_extra.color[2] = fade_step;

    for (i = 0; i < 8; i++) {
        rand_sample = rand();
        elapsed_time = (f32)(0x20U - spell->timer);
        effect_particle_extra.param_00 =
            (elapsed_time * 0.5f) + (((f32)(rand_sample & 0xFFFF) * (1.0f / 65536.0f)) * 12.0f);
        spawn_vel[0] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.7853982f) + 0.5235988f;
        spawn_vel[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        Vector_Copy(spawn_pos, spell->pos);

        radial_dist = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 768.0f) + 256.0f;
        spawn_pos[0] -= radial_dist * sinf(spawn_vel[1]);
        spawn_pos[1] -= (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 512.0f) - 256.0f;
        spawn_color.vec[3] = 96.0f;
        spawn_pos[2] -= radial_dist * cosf(spawn_vel[1]);

        particle_scale = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.0f) + 3.0f;
        spawn_scale[2] = particle_scale;
        spawn_scale[1] = particle_scale;
        spawn_scale[0] = particle_scale;
        effect_particle_extra.param_10 = particle_scale / (f32)effect_particle_params.life;
        effect_spawn_particle(0x59, 0x20, spawn_pos, spawn_vel, spawn_scale, spawn_color.vec);
    }
}

void ui_spell_burst_noop_a(void) {
}

void ui_spell_burst_noop_b(void) {
}

void ui_spell_burst_noop_c(void) {
}

void ui_spell_burst_noop_d(void) {
}

void ui_spell_burst_noop_e(void) {
}

void ui_spell_burst_noop_f(void) {
}
