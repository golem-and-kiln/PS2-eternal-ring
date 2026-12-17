/* Player target-tracking spell direction calculation (0x00194D08 - 0x00194D33). */
#include "common.h"
#include "player/player_w37_f.h"

s32 player_w37_f_calc_target_dir(PlayerW37FSpell *spell) {
    PlayerW37FTarget *target;

    target = spell->target;
    if (target == NULL) {
        return -1;
    }
    if (target->cur_hp <= 0) {
        return -1;
    }
    Vector_Subtract(spell->dir, spell->pos, target->actor->pos);
    return 0;
}
