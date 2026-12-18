/* Winged flyer hover collision-action step handler (0x0013AD40 - 0x0013AE9C). */
#ifndef ER_COLLISION_COLLISION_W41_F_H
#define ER_COLLISION_COLLISION_W41_F_H

#include "common.h"

typedef struct {
    u8 pad_00[0x147]; /* 0x000 */
    u8 anim_flags;    /* 0x147 */
} CollisionW41FActor;

typedef struct {
    u8 pad_00[0x10];  /* 0x000 */
    s32 state_timer;  /* 0x010 */
    u8 pad_14[0x58];  /* 0x014 */
    s16 step_timer;   /* 0x06C */
    s16 step_state;   /* 0x06E */
} CollisionW41FCtrl;

void collision_w41_f_flyer_hover_step(CollisionW41FCtrl *ctrl, CollisionW41FActor *actor);

#endif
