/* Spell target slot binding by faction (0x0017D328 - 0x0017D393). */
#include "common.h"
#include "effect/effect_w46_e.h"

void effect_w46_e_bind_spell_target(EffectW46ESpell *spell) {
    switch ((s32)((spell->flags.raw & 0x300) >> 8)) {
    case 0:
        break;
    case 1:
        spell->target = effect_find_nearest_target(NULL);
        break;
    case 2:
        spell->target = &player_actor_slot;
        break;
    case 3:
        break;
    }
}
