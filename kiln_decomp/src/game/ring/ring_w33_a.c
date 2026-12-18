/* Ring spell launch velocity helper (0x001AEF18 - 0x001AEF8C). */
#include "common.h"
#include "ring/ring_w33_a.h"
#include <math.h>

void ring_w33_a_set_launch_vel(RingW33ASpell *spell) {
    f32 pitch;

    pitch = effect_w29_b_calc_launch_pitch(spell);
    spell->vel[1] = -spell->meta->speed * sinf(pitch);
    spell->vel[0] = spell->meta->speed * cosf(pitch);
}
