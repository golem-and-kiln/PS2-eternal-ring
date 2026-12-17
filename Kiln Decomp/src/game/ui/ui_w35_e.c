/* Spell no-op callbacks and ring B emitter (0x001B7B10 - 0x001B7D57). */
#include "common.h"
#include "ui/ui_w35_e.h"
#include <stdlib.h>
#include <string.h>

void ui_w35_e_noop_a(void) {
}

void ui_w35_e_noop_b(void) {
}

void ui_w35_e_noop_c(void) {
}

void ui_w35_e_noop_d(void) {
}

void ui_w35_e_noop_e(void) {
}

void ui_w35_e_noop_f(void) {
}

void ui_w35_e_noop_g(void) {
}

void ui_w35_e_noop_h(void) {
}

void ui_w35_e_noop_i(void) {
}

void ui_w35_e_noop_j(void) {
}

void ui_w35_e_noop_k(void) {
}

void ui_w35_e_noop_l(void) {
}

void ui_w35_e_noop_m(void) {
}

void ui_w35_e_noop_n(void) {
}

void ui_w35_e_ring_b_init(UiW35ESpell *spell) {
    spell->active_flag = 0;
    spell->timer = 0x64;
}

void ui_w35_e_ring_b_update(UiW35ESpell *spell) {
    f32 work_pos[4];
    f32 work_vel[4];
    f32 work_scale[4];
    UiW35EVec4 color;
    f32 scale_val;
    f32 zero;

    memset(work_pos, 0, sizeof(work_pos));
    work_pos[3] = 1.0f;
    memset(work_vel, 0, sizeof(work_vel));
    work_vel[3] = 1.0f;
    memset(work_scale, 0, sizeof(work_scale));
    work_scale[3] = 1.0f;
    color = effect_color_127_64_vec4;
    if ((spell->timer % 6U) == 0) {
        zero = 0.0f;
        effect_particle_params.life = 0x3C;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_00 = 5.0f;
        effect_particle_extra.param_0C = zero;
        effect_particle_extra.param_08 = zero;
        effect_particle_extra.param_04 = zero;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] = effect_particle_extra.color[2] = 0.2f;
        effect_particle_extra.param_10 = 0.09f;
        scale_val = (2.0f * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))) + 1.0f;
        work_scale[0] = work_scale[1] = work_scale[2] = scale_val;
        work_vel[0] = (HALF_PI + (PI / 32.0f)) - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * (PI / 16.0f));
        work_vel[1] = PI - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI);
        work_vel[2] = zero;
        effect_spawn_particle(5, 0x27, spell->pos, work_vel, work_scale, color.vec);
        effect_w29_b_set_spell_faction(spell, 0);
    }
}
