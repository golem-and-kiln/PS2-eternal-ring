/* Spell actor hit-check wrappers (0x0017CBD0 - 0x0017CC1F). */
#include "common.h"
#include "effect/effect_w46_e.h"

s32 effect_w46_e_check_actor_hit_a(EffectW46ESpell *spell, EffectW46EActorSlot *actor_slot) {
    return core_w33_i_check_spell_actor_hit(actor_slot, spell, 0);
}

s32 effect_w46_e_check_actor_hit_b(EffectW46ESpell *spell, EffectW46EActorSlot *actor_slot) {
    return core_w33_i_check_spell_actor_hit(actor_slot, spell, 1);
}
