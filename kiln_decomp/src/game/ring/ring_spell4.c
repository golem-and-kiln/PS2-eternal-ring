/* Ring barrier spell initialization. */
#include "common.h"
#include "ring/ring_spell.h"

void ring_spell_barrier_init(RingSpell *spell) {
    RingSpell *preset;
    RenderWorkState *render_work;

    effect_w29_b_set_spell_faction(spell, 0);
    sound_ops_a_play_se_simple(0x214, 0x370050);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        *spell = *preset;
        render_work = &player_render_work;
        *(s32 *)&render_work->pad7C[0x120] = 0x6CC;
        spell->timer = 2;
        preset->active = 0;
        return;
    }
    player_barrier_lightning_timer[0] = 0x708;
    spell->timer = 2;
    spell->active_flag = 0;
}
