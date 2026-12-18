/* Ring seal hold/fade state handlers and XY velocity helper. */
#include "common.h"
#include "ring/ring_act.h"
#include <math.h>

// match: ring_act_set_xy_velocity passes RingActSpell* implicitly in $a0
extern f32 effect_w29_b_calc_launch_pitch();
extern void ring_seal_emit_wings(RingActSpell *spell, s32 fade_steps);

void ring_act_seal_hold(RingActSpell *spell) {
    ring_seal_emit_wings(spell, spell->timer);
}

void ring_act_seal_fade(RingActSpell *spell) {
    sceVu0FVECTOR color;
    u32 timer;

    menu_spell_get_palette_color(color, 1, 1.0f);
    timer = spell->timer;
    if (timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40 - timer) * 0.0625f);
        return;
    }
    effect_w33_c_spawn_camera_flash(color, (f32)timer / 48.0f);
}

void ring_act_set_xy_velocity(RingActSpell *spell) {
    f32 angle;

    angle = effect_w29_b_calc_launch_pitch();
    spell->vel[1] = -spell->meta->speed * sinf(angle);
    spell->vel[0] = spell->meta->speed * cosf(angle);
}
