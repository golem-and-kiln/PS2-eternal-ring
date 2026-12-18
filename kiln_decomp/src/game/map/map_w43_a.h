/* Enemy flyer hover state handler. */
#ifndef ER_MAP_MAP_W43_A_H
#define ER_MAP_MAP_W43_A_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} MapW43AFlyerActor;

typedef struct {
    u8 pad_00[0x2C];   /* 0x00 */
    s32 move_timer;    /* 0x2C */
    u8 pad_30[0x24];   /* 0x30 */
    f32 hover_height;  /* 0x54 */
    u8 pad_58[0x14];   /* 0x58 */
    s16 step_timer;    /* 0x6C */
} MapW43AFlyerCtrl;

void map_w43_a_flyer_hover(MapW43AFlyerCtrl *ctrl, MapW43AFlyerActor *target);

#endif
