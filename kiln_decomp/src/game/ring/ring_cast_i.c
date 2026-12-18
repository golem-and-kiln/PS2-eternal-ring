/* Ring cast target position sync helper (0x001AB410 - 0x001AB47C). */
#include "common.h"
#include "ring/ring_cast_i.h"

s32 ring_cast_i_sync_target_pos(RingCastISpell *spell) {
    RingCastITarget *target;

    target = (RingCastITarget *)spell->target;
    if (target == NULL) {
        return -1;
    }
    Vector_Copy(spell->pos, target->actor->position);
    spell->pos[1] -= target->actor->scale_alt * 0.5f;
    return 0;
}
