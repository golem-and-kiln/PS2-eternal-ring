/* Collision channel animation selection helpers (0x0013D4D0 - 0x0013D5D0). */
#ifndef ER_COLLISION_COLLISION_W42_D_H
#define ER_COLLISION_COLLISION_W42_D_H

#include "common.h"

typedef struct {
    u8 pad_00[0x149]; /* 0x000 */
    u8 anim_channel;  /* 0x149 */
} CollisionW42DActor;

typedef struct {
    CollisionW42DActor *actor; /* 0x00 */
} CollisionW42DCtrl;

s32 collision_w42_d_play_channel_anim_a(CollisionW42DCtrl *ctrl);
s32 collision_w42_d_play_channel_anim_b(CollisionW42DCtrl *ctrl);

#endif
