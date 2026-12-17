/* Effect XZ aiming helper. */
#include "common.h"
#include "item/item_w44_c.h"

void item_w44_c_aim_effect_xz(ItemW44CEffect *effect, f32 *target_pos) {
    effect->rot[1] = atan2f(-(target_pos[0] - effect->pos[0]), -(target_pos[2] - effect->pos[2]));
    effect->drag = Vec_DistanceXZ(target_pos, effect->pos);
}
