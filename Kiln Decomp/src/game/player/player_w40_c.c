/* Player spell target hit-check helper (0x001A0148 - 0x001A0203). */
#include "common.h"
#include "player/player_w40_c.h"
#include <string.h>

s32 player_w40_c_check_target_hit(PlayerW40CSpell *spell) {
    f32 work_vec[4];
    f32 dist;
    PlayerW40CTarget *target;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    target = spell->target;
    if (spell->timer < 0x3D || spell->timer >= 0x2D0) {
        return 1;
    }
    if (target == NULL) {
        return 1;
    }
    if (target->active == 0) {
        spell->target = NULL;
        return 1;
    }
    if (effect_check_target_in_view(target, &dist) != 0) {
        spell->target = NULL;
        return 1;
    }
    dist = Vec_Distance3D(spell->pos, target->pos);
    if (dist <= spell->meta->radius + target->meta->radius) {
        return 2;
    }
    return 0;
}
