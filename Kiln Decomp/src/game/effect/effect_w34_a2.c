/* Projectile spell vector setup noop (0x00189360 - 0x001893DB). */
#include "common.h"
#include "effect/effect_w34_a.h"
#include <string.h>

void effect_w34_a_spell_noop(EffectW34ASpell *spell) {
    f32 work_vec[4];
    f32 rot_vec[4];

    (void)spell;
    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
}
