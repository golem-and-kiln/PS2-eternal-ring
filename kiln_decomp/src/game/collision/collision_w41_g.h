/* Boss head bone aim update. */
#ifndef ER_COLLISION_COLLISION_W41_G_H
#define ER_COLLISION_COLLISION_W41_G_H

#include "common.h"

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x40]; /* 0x60 */
} CollisionW41GBone; /* 0xA0 */

typedef struct {
    u8 pad_00[0xE0];          /* 0x00 */
    CollisionW41GBone *bones; /* 0xE0 */
} CollisionW41GActor;

typedef struct {
    u8 pad_00[0x130]; /* 0x000 */
    f32 *target_pos;  /* 0x130 */
} CollisionW41GCtrl;

void collision_w41_g_ease_bone_aim(CollisionW41GCtrl *ctrl, CollisionW41GActor *actor);

#endif
