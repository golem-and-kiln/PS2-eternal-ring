/* Player spell reflection helper (0x00192F88 - 0x0019301B). */
#include "common.h"
#include "player/player_w48_g.h"

void player_w48_g_reflect_target_spell(PlayerW48GSpell *spell) {
    PlayerW48GSpell *target;
    f32 rot_y;

    target = spell->target;
    rot_y = target->rot[1] + PI;
    target->rot[1] = rot_y;
    target->rot[0] = -target->rot[0];
    if (rot_y > PI) {
        rot_y -= TWO_PI;
    } else {
        rot_y -= (rot_y < -PI) ? -TWO_PI : 0.0f;
    }
    target->flags &= ~0x300U;
    target->rot[1] = rot_y;
    target->flags |= spell->flags & 0x300U;
    sound_ops_a_play_se_3d(0x208, 0x3C006C, spell->pos, 2560.0f);
}
