/* Enemy/particle action callbacks: velocity orientation (0x0015CDB8 - 0x0015CE5B). */
#include "common.h"
#include "enemy/enemy_act_a.h"
#include <math.h>

void enemy_act_a_orient_from_vel(EnemyActAEffect *effect) {
    f32 xz_speed;
    f32 pitch;

    xz_speed = sqrtf((effect->vel[0] * effect->vel[0]) + (effect->vel[2] * effect->vel[2]));
    effect->rot[1] = atan2f(effect->vel[0], effect->vel[2]);
    pitch = atan2f(-effect->vel[1], xz_speed);
    effect->rot[0] = pitch;
    if ((effect->sub_flags & 0x100) == 0) {
        effect->rot[0] = pitch + HALF_PI;
    }
}
