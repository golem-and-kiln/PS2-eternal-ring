/* Serpent falling collision-action helper (0x0013F3B0 - 0x0013F467). */
#ifndef ER_COLLISION_COLLISION_W47_B_H
#define ER_COLLISION_COLLISION_W47_B_H

#include "common.h"

typedef struct {
    u8 pad_00[0xA0]; /* 0x000 */
    f32 rot[4];      /* 0x0A0 */
} CollisionW47BActor;

typedef struct {
    CollisionW47BActor *actor; /* 0x000 */
    u8 pad_04[0x2C];           /* 0x004 */
    f32 aim_pos[3];            /* 0x030 */
    u8 pad_3C[0x32];           /* 0x03C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[0x20];           /* 0x070 */
    f32 velocity[4];           /* 0x090 */
    u8 pad_A0[0x10];           /* 0x0A0 */
    f32 fall_accel;            /* 0x0B0 */
} CollisionW47BCtrl;

void collision_w47_b_serpent_fall_step(CollisionW47BCtrl *ctrl, CollisionW47BActor *actor);

#endif
