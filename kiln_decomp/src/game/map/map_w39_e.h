/* Orb creature sweep attack state machine handler (0x00152AC8 - 0x00152B88). */
#ifndef ER_MAP_MAP_W39_E_H
#define ER_MAP_MAP_W39_E_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
    f32 rot[4];      /* 0xA0 */
} MapW39EActor;

typedef struct {
    u8 pad_00[0x10];  /* 0x00 */
    s32 action_timer; /* 0x10 */
    u8 pad_14[0x18];  /* 0x14 */
    void *linked;     /* 0x2C */
    u8 pad_30[0x3C];  /* 0x30 */
    s16 step_timer;   /* 0x6C */
    s16 step_state;   /* 0x6E */
} MapW39ECtrl;

void map_w39_e_orb_sweep_attack(MapW39ECtrl *ctrl, MapW39EActor *actor);

#endif
