/* Player burst spell initialization. */
#include "common.h"
#include "player/player_act.h"

extern s32 sound_ops_a_play_se_simple(s32 param0, s32 param1);
extern void effect_w29_b_set_spell_faction(SpellProjectile *spell, s32 param);
extern void player_spell_emit_burst_beams(void);

void player_spell_burst_init(SpellProjectile *spell) {
    spell->active_flag = 0;
    spell->timer = 0x20;
    sound_ops_a_play_se_simple(0x203, 0x3C006C);
    player_spell_emit_burst_beams();
    effect_w29_b_set_spell_faction(spell, 0);
}
