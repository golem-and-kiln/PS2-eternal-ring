/* Ring beam spell init, dispatcher, charge, and fire updates (0x001AF658 - 0x001AF86C). */
#include "common.h"
#include "ring/ring_w33_a.h"
#include <stdint.h>
#include <string.h>

void ring_w33_a_init_beam_spell(RingW33ASpell *spell) {
    spell->state = 0;
    spell->timer = 0xD7;
}

void ring_w33_a_update_beam_spell(RingW33ASpell *spell) {
    ring_beam_tornado_spell_funcs[spell->state](spell);
}

void ring_w33_a_beam_charge_update(RingW33ASpell *spell) {
    f32 pos[4];
    u32 timer;

    Vector_Copy(pos, (void *)(uintptr_t)(u32)(stage_actor_model_slots + 0x2490));
    pos[1] -= 115.0f;
    ui_menu_effect_step_back_by_rot(pos, (f32 *)(uintptr_t)(u32)(stage_actor_model_slots + 0x24A0));
    ring_beam_spawn_charge_fx(spell, pos, (f32 *)(uintptr_t)(u32)(stage_actor_model_slots + 0x24A0));
    timer = spell->timer;
    if (timer == 1) {
        spell->state = timer;
        spell->timer = 0x78;
        ui_menu_effect_aim_player_bones(spell);
    }
}

void ring_w33_a_beam_fire_update(RingW33ASpell *spell) {
    f32 rot[4];
    RingW33AVec4 scale;
    RingW33AVec4 color;
    u32 timer;
    f32 scale_factor;

    memset(rot, 0, sizeof(rot));
    timer = spell->timer;
    rot[3] = 1.0f;
    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    if (timer >= 0x1EU) {
        scale_factor = (f32)(0x78U - timer) / 90.0f;
    } else {
        scale_factor = 1.0f;
    }
    ui_menu_effect_aim_player_bones(spell);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Scale(color.vec, color.vec, scale_factor);
    effect_spawn_particle(0x4A, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    if (spell->timer == 1) {
        spell->timer = 2;
    }
}
