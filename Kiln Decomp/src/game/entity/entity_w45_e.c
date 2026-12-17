/* Direction vector to Euler angles helpers (0x00130930 - 0x00130A83). */
#include "common.h"
#include "entity/entity_w45_e.h"
#include <math.h>

void entity_w45_e_dir_to_angles(f32 *out_angles, f32 *dir) {
    out_angles[0] = atan2f(-dir[1], sqrtf(dir[0] * dir[0] + dir[2] * dir[2]));
    out_angles[1] = atan2f(dir[0], dir[2]);
}

void entity_w45_e_dir_to_wrapped_angles(f32 *out_angles, f32 *dir) {
    f32 yaw;

    out_angles[0] = atan2f(-dir[1], sqrtf(dir[0] * dir[0] + dir[2] * dir[2]));
    yaw = atan2f(dir[0], dir[2]) + TWO_PI;
    out_angles[1] = (yaw - (f32)(s32)(yaw / TWO_PI) * TWO_PI) - PI;
}
