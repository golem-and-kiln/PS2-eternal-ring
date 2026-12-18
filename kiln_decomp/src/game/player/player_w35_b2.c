/* Player spell target-relative positioning helper (0x001A1838 - 0x001A187F). */
#include "common.h"
#include "player/player_w35_b.h"

s32 player_w35_b_snap_to_target(PlayerW35BSpell *spell) {
    PlayerW35BTarget *target;

    target = spell->target;
    if (target == NULL) {
        return -1;
    }
    if (target->cur_hp <= 0) {
        return -1;
    }
    Vector_Add(spell->pos, target->actor->pos, spell->offset);
    return 0;
}
