/* Ring aura spell initialization. */
#include "common.h"
#include "ring/ring_act.h"

extern s32 sound_ops_a_play_se_simple(s32 param0, s32 param1);
extern void effect_w29_b_set_spell_faction(RingActSpell *spell, s32 param);

void ring_act_aura_init(RingActSpell *spell) {
    RingActSpell *preset;

    effect_w29_b_set_spell_faction(spell, 0);
    sound_ops_a_play_se_simple(0x206, 0x360050);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        *spell = *preset;
        ((RingActRenderView *)&player_render_work)->aura_timer = 0x23A;
        spell->timer = 2;
        preset->active = 0;
        return;
    }
    player_magic_barrier_timers[0] = 0x258;
    spell->timer = 2;
    spell->state = 0;
}
