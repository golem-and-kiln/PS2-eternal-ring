/* Spell target center tracking helper (0x0017D598 - 0x0017D603). */
#include "common.h"
#include "effect/effect_w33_c.h"

s32 effect_w33_c_follow_target_center(EffectW33CSpell *spell) {
    EffectW33CActorSlot *target = spell->target;

    if (target == NULL) {
        return -1;
    }
    Vector_Copy(spell->pos, target->actor->pos);
    spell->pos[1] -= target->actor->height * 0.5f;
    return 0;
}
