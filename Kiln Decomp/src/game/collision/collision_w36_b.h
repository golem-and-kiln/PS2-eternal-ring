/* Target engagement check for flying collision-action entities (0x0013DEE8 - 0x0013DF8F). */
#ifndef ER_COLLISION_COLLISION_W36_B_H
#define ER_COLLISION_COLLISION_W36_B_H

#include "common.h"

typedef struct {
    u8 pad_00[0x130]; /* 0x000 */
    f32 range_dist;   /* 0x130 */
} CollisionW36BActor;

typedef struct CollisionW36BCtrl CollisionW36BCtrl;

struct CollisionW36BCtrl {
    CollisionW36BActor *actor; /* 0x000 */
    u8 pad_04[0x0A];           /* 0x004 */
    s8 patrol_mode;            /* 0x00E */
    u8 pad_0F[0x71];           /* 0x00F */
    f32 spawn_pos[4];          /* 0x080 */
    u8 pad_90[0x58];           /* 0x090 */
    CollisionW36BCtrl *parent; /* 0x0E8 */
    u8 pad_EC[0x44];           /* 0x0EC */
    f32 *target_pos;           /* 0x130 */
};

s32 collision_w36_b_should_engage_target(CollisionW36BCtrl *ctrl);

#endif
