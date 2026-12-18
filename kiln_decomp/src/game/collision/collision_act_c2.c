/* Serpent bone Euler clamping helper (part 2: 0x00140698 - 0x001407EF). */
#include "common.h"
#include "collision/collision_act_c.h"
#include <math.h>

extern f32 atan2f(f32 y, f32 x);

#define WRAP_SIGNED_ANGLE(expr) \
    (((expr) + TWO_PI) - (f32)(s32)(((expr) + TWO_PI) / TWO_PI) * TWO_PI - PI)

void collision_act_c_clamp_bone_euler(f32 *out_euler, f32 *dir, f32 max_pitch, f32 max_yaw, f32 unused_roll) {
    f32 angles[4];

    (void)unused_roll;

    angles[0] = -atan2f(-dir[1], sqrtf(dir[0] * dir[0] + dir[2] * dir[2]));
    angles[1] = WRAP_SIGNED_ANGLE(atan2f(dir[0], dir[2]));
    out_euler[0] = (angles[0] < max_pitch) ? -max_pitch : ((max_pitch < angles[0]) ? max_pitch : angles[0]);
    out_euler[1] = (angles[1] < max_yaw) ? -max_yaw : ((max_yaw < angles[1]) ? max_yaw : angles[1]);
    out_euler[2] = 0.0f;
}
