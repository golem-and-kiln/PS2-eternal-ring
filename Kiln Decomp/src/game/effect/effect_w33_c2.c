/* Spell hit bitmask helpers for actor and player hits (0x0017D398 - 0x0017D407). */
#include "common.h"
#include "effect/effect_w33_c.h"

s32 effect_w33_c_is_actor_hit(EffectW33CSpell *spell, EffectW33CActorSlot *actor_slot) {
    u8 bit_idx = actor_slot->bit_index;

    return (spell->hit_bits[bit_idx >> 3] >> (bit_idx & 7)) & 1;
}

void effect_w33_c_mark_actor_hit(EffectW33CSpell *spell, EffectW33CActorSlot *actor_slot) {
    u8 bit_idx = actor_slot->bit_index;

    spell->hit_bits[bit_idx >> 3] |= 1 << (bit_idx & 7);
}

u64 effect_w33_c_is_player_hit(EffectW33CSpell *spell) {
    u64 flag_val = spell->hit_bits[7];

    return flag_val >> 7;
}

void effect_w33_c_mark_player_hit(EffectW33CSpell *spell) {
    spell->hit_bits[7] |= 0x80;
}
